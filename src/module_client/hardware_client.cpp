#include "module_client/hardware_client.hpp"

// ---- Hardware client constructor -----
hardware_client::HardwareClient::HardwareClient(rclcpp::Node& node)
{
    // ----- Reference to node -----
    this -> node_ = &node;
    
    // ----- Create client -----
    client_ = rclcpp_action::create_client<Hardware>
    (
        this -> node_, 
        "/hardware/execute"
    );

    // ----- Wait until server is ready -----
    timer_ = this -> node_ -> create_wall_timer
    (
        std::chrono::milliseconds(100),
        [this]()
        {
           if (client_ ->action_server_is_ready())
           {
               RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Hardware action server is ready.");
               timer_->cancel();
           }
        }
    );

    // ----- Declare callbacks (goal, feedback, result) -----
    // Goal callback
    this -> options_.goal_response_callback = [this](const hardware_client::GoalHandle::ConstSharedPtr& goal_handle_)
    {
        if(!goal_handle_)
        {
            RCLCPP_ERROR(this->node_->get_logger(),"ExecutorManager -> Goal was reject by HardwareManager");
            return;
        }
        RCLCPP_INFO(this->node_->get_logger(),"ExecutorManager -> Goal accepted by HardwareManager");
    };

    // Feedback callback
    this -> options_.feedback_callback = [this](hardware_client::GoalHandle::SharedPtr, 
        const std::shared_ptr<const hardware_client::Hardware::Feedback> feedback_)
    {
        RCLCPP_INFO
        (
            this->node_->get_logger(),
            "ExecutorManager -> HardwareManager Feedback: %s",
            feedback_->status_message.c_str()
        );
    };

    // Result callback
    this -> options_.result_callback = [this](const hardware_client::GoalHandle::WrappedResult& result)
    {
        switch (result.code)
        {
            case rclcpp_action::ResultCode::SUCCEEDED:
                RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Hardware goal succeeded.");
                break;
                        
            case rclcpp_action::ResultCode::ABORTED:
                RCLCPP_ERROR(this->node_->get_logger(), "ExecutorManager -> Hardware goal was aborted.");
                break;
            
            case rclcpp_action::ResultCode::CANCELED:
                RCLCPP_WARN(this->node_->get_logger(), "ExecutorManager -> Hardware goal was canceled.");
                break;
                        
            default:
                RCLCPP_ERROR(this->node_->get_logger(), "ExecutorManager -> Hardware goal - unknown result code.");
                break;
        }
    };
}

// ----- Move torse method -----
void hardware_client::HardwareClient::moveTorso(void)
{
    this -> goal_.type = hardware_client::Hardware::Goal::DIRECT;
    this -> goal_.component = hardware_client::Hardware::Goal::TORSO;
    this -> goal_.positions = {0.15};

    this -> client_ -> async_send_goal(this -> goal_, this -> options_);
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Goal sent to HardwareManager: torso pose") ;
}

void hardware_client::HardwareClient::moveArm(void)
{
    this -> goal_.type = hardware_client::Hardware::Goal::DIRECT;
    this -> goal_.component = hardware_client::Hardware::Goal::TORSO;
    this -> goal_.positions = {0.0};

    this -> client_ -> async_send_goal(this -> goal_, this -> options_);
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Goal sent to HardwareManager: torso pose") ;
}