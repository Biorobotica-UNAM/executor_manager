// ----- Executor Manager Library -----
#include "executor_manager/executor_manager.hpp"

namespace executor_manager
{
    class ExecutorNode final : public rclcpp::Node
    {
        public:
            ExecutorNode() : Node("executor_manager_node"),
                             navigation_(*this),
                             hardware_(*this),
                             executor_server_(*this),
                             event_handler_(),
                             execution_controller_(*this, event_handler_)
            {
                // ----- Subscription to an empty message -----
                subscription_location_ = create_subscription<std_msgs::msg::Empty>(
                    "start_navigation_location", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received start_navigation message.");
                        navigation_.callLocation("basket");
                    });
                
                subscription_pose_ = create_subscription<std_msgs::msg::Empty>(
                    "start_navigation_pose", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received start_navigation message.");
                        navigation_.callPose(0.0, 0.0, 0.0);
                    });

                subscription_torso_up_ = create_subscription<std_msgs::msg::Empty>(
                    "start_torso_up", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received start_torso_up message.");
                        hardware_.moveTorso();
                    });
                
                subscription_torso_down_ = create_subscription<std_msgs::msg::Empty>(
                    "start_torso_down", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received start_torso_down message.");
                        hardware_.moveArm();
                    });

                subscription_controller_test_ = create_subscription<std_msgs::msg::Empty>(
                    "wakeup_thread", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received wakeup_thread message.");
                        execution_controller_.wakeup();
                    });

                subscription_event_push_normal_ = create_subscription<std_msgs::msg::Empty>(
                    "event_push_normal", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received normal event push message.");
                        event_handler::Event event;
                        event.event_type = event_handler::EventType::OPERATION_ACCEPTED;
                        event.priority = event_handler::Priority::NORMAL;
                        event_handler_.push(event);
                    });

                subscription_event_push_high_ = create_subscription<std_msgs::msg::Empty>(
                    "event_push_high", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received high priority event push message.");
                        event_handler::Event event;
                        event.event_type = event_handler::EventType::CANCEL_REQUEST;
                        event.priority = event_handler::Priority::HIGH;
                        event_handler_.push(event);
                    });
                
                subscription_event_get_top_ = create_subscription<std_msgs::msg::Empty>(
                    "event_get_top", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received event get-top message.");
                        std::optional<event_handler::Event> top = event_handler_.get_top();

                        RCLCPP_INFO(get_logger(), "Event top: sequence: %d\tpriority: %d\t",top->sequence, top->priority);
                    });

                subscription_event_clear_ = create_subscription<std_msgs::msg::Empty>(
                    "event_clear", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received clear");
                        event_handler_.clear();
                    });

                // ----- Starting Thread -----
                execution_controller_.start();
            }

        private:
            executor_server::ExecutorServer executor_server_;
            
            navigation_client::NavigationClient navigation_;
            hardware_client::HardwareClient hardware_;

            event_handler::EventHandler event_handler_;

            execution_controller::ExecutionController execution_controller_;

            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_location_;
            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_pose_;

            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_torso_up_;
            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_torso_down_;

            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_controller_test_;

            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_event_push_normal_;
            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_event_push_high_;
            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_event_get_top_;
            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_event_clear_;
    };

}

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<executor_manager::ExecutorNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}