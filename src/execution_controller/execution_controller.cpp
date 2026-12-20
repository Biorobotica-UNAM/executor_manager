#include "execution_controller/execution_controller.hpp"
            
// ----- Constructor -----
execution_controller::ExecutionController::ExecutionController(rclcpp::Node& node, event_handler::EventHandler& event_handler)
{
    this->node_ = &node;
    this->event_handler_ = &event_handler;
    this -> state_ = State::INIT;
    RCLCPP_INFO(this -> node_ -> get_logger(), "ExecutorManager -> Initialincing controller -- State: IDLE");   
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
    std::call_once(this->init_flag_, [this]()
    {
        RCLCPP_INFO(this -> node_ -> get_logger(), "ExecutorManager -> Initialincing thread controller");
        this -> state_ = State::IDLE;
        this -> running_ = true;
        this -> worker_ = std::thread(&execution_controller::ExecutionController::run, this);
    });
}

// ----- Lifecycle worker -----
void execution_controller::ExecutionController::run()
{
    auto current_event = event_handler_->get_top();
    /*if(current_event.has_value())
    {

    }
    else
    {

    }*/
}

void execution_controller::ExecutionController::execute()
{
    int i = 0;
    
    while(i < 15)
    {
        RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Controller dummy: %d", i);
        i++;
    }

    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Controller dummy: end execution");
}

void execution_controller::ExecutionController::wakeup()
{
    {
        std::lock_guard<std::mutex> lock(this->mutex_);
        this->ready_ = true;
        RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Wakeup thread");
    }
    this -> condition_variable_.notify_one();
}

void execution_controller::ExecutionController::stop()
{
    // ----- Locking mutex -----
    {
        std::lock_guard<std::mutex> lock(this->mutex_);
        this->running_= false;
    }

    this -> state_ = State::DONE;

    // ----- Notify to condition_variable ------
    this -> condition_variable_.notify_one();

    // ----- Kill thread -----
    if(this->worker_.joinable())
    {
        this->worker_.join();
    }
}