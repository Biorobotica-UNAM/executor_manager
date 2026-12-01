#include "module_client/navigation_client.hpp"

// ---- Navigation client constructor -----
navigation_client::NavigationClient::NavigationClient(rclcpp::Node& node)
{
    // ----- Reference to node -----
    this -> node_ = &node;
    
    // ----- Create client -----
    client_ = rclcpp_action::create_client<Navigation>
    (
        this -> node_, 
        "/navigation/navigate"
    );

    // ----- Wait until server is ready -----
    timer_ = this -> node_ -> create_wall_timer
    (
        std::chrono::milliseconds(100),
        [this]()
        {
           if (client_ ->action_server_is_ready())
           {
               RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Navigation action server is ready.");
               timer_->cancel();
           }
        }
    );

    // ----- Declare callbacks (goal, feedback, result) -----
    // Goal callback
    this -> options_.goal_response_callback = [this](const navigation_client::GoalHandle::ConstSharedPtr& goal_handle_)
    {
        if(!goal_handle_)
        {
            RCLCPP_ERROR(this->node_->get_logger(),"ExecutorManager -> Goal was reject by NavigationManager");
            return;
        }
        RCLCPP_INFO(this->node_->get_logger(),"ExecutorManager -> Goal accepted by NavigationManager");
    };

    // Feedback callback
    this -> options_.feedback_callback = [this](navigation_client::GoalHandle::SharedPtr, 
        const std::shared_ptr<const navigation_client::Navigation::Feedback> feedback_)
    {
        RCLCPP_INFO
        (
            this->node_->get_logger(),
            "ExecutorManager -> NavigationManager Feedback: %s",
            feedback_->status_message.c_str()
        );
    };

    // Result callback
    this -> options_.result_callback = [this](const navigation_client::GoalHandle::WrappedResult& result)
    {
        switch (result.code)
        {
            case rclcpp_action::ResultCode::SUCCEEDED:
                RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Navigation goal succeeded.");
                break;
                        
            case rclcpp_action::ResultCode::ABORTED:
                RCLCPP_ERROR(this->node_->get_logger(), "ExecutorManager -> Navigation goal was aborted.");
                break;
            
            case rclcpp_action::ResultCode::CANCELED:
                RCLCPP_WARN(this->node_->get_logger(), "ExecutorManager -> Navigation goal was canceled.");
                break;
                        
            default:
                RCLCPP_ERROR(this->node_->get_logger(), "ExecutorManager -> Navigation goal - unknown result code.");
                break;
        }
    };
}

void navigation_client::NavigationClient::callLocation(std::string location)
{
    // ----- Set message -----
    this -> goal_.target_type = navigation_client::Navigation::Goal::LOCATION;
    this -> goal_.location_name = location;
    this -> goal_.move_head = true;
    
    // ----- Send goal -----
    this -> client_ -> async_send_goal(this->goal_, this->options_);
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Goal sent to NavigationManager(Location)");
}

void navigation_client::NavigationClient::callPose(float x, float y, float yaw)

{
    // ----- Set message -----
    this -> goal_.target_type = navigation_client::Navigation::Goal::POSE;
    this -> goal_.pose.pose.position.x = x;
    this -> goal_.pose.pose.position.y = y;
    this -> goal_.pose.pose.orientation.z = std::sin(yaw/2.0);
    this -> goal_.pose.pose.orientation.w = std::cos(yaw/2.0);
    this -> goal_.move_head = true;

    // ---- Send goal -----
    this -> client_ -> async_send_goal(this->goal_, this->options_);
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Goal sent to NavigationManager(Pose)");
}
