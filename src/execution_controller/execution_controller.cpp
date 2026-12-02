#include "execution_controller/execution_controller.hpp"\
            
// ----- Constructor -----
execution_controller::ExecutionController::ExecutionController(rclcpp::Node& node)
{
    this->node_ = &node;
    this -> state_ = State::IDLE;
    RCLCPP_INFO(this -> node_ -> get_logger(), "ExecutorManager -> Initialincing controller");   
}

// ----- Destructor -----
execution_controller::ExecutionController::~ExecutionController()
{
    if(node_ != nullptr && rclcpp::ok())
        RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Destroying controller hahaha >:) ");
    this->stop();

}

// ----- Start threat funtion -----
void execution_controller::ExecutionController::start()
{
    // ----- Locking mutex -----
    std::lock_guard<std::mutex> lock(this->mutex_);
    // ----- Set state variables
    this->running_= true;
    
    RCLCPP_INFO(this -> node_ -> get_logger(), "ExecutorManager -> Initialincing thread controller");   
    this->worker_ = std::thread(&execution_controller::ExecutionController::run, this);
}

// ----- Lifecycle worker -----
void execution_controller::ExecutionController::run()
{
    // ----- Locking mutex -----
    std::unique_lock<std::mutex> lock(this->mutex_);
    int i = 0;
    while(this->running_)
    {
        if(i < 100)
        {
            RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Controller dummy: %d", i);
            i++;
        }
        else
        {
            this -> running_ = false;
            RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Controller dummy: end execution");
        }
        
    }
}

void execution_controller::ExecutionController::stop()
{
    // ----- Locking mutex -----
    {
        std::lock_guard<std::mutex> lock(this->mutex_);
        if(!this->running_) return;
        this->running_= false;
    }

    // ----- Notify to condition_variable ------
    this -> condition_variable_.notify_all();

    // ----- Kill thread -----
    if(this->worker_.joinable())
    {
        this->worker_.join();
    }
}