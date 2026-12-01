// ----- Executor Manager Libraries -----
#include "executor_manager/executor_manager.hpp"

namespace executor_manager
{
    class ExecutorNode final : public rclcpp::Node
    {
        public:
            ExecutorNode() : Node("executor_manager_node"),
                             navigation_(*this),
                             hardware_(*this),
                             executor_server(*this)
            {
                // ----- Subscription to an empty message -----
                subcription_location_ = create_subscription<std_msgs::msg::Empty>(
                    "start_navigation_location", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received start_navigation message.");
                        send_navigation_goal_location();
                    });
                
                subcription_pose_ = create_subscription<std_msgs::msg::Empty>(
                    "start_navigation_pose", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received start_navigation message.");
                        send_navigation_goal_pose();
                    });

                subscription_torso_up_ = create_subscription<std_msgs::msg::Empty>(
                    "start_torso_up", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received start_navigation message.");
                        send_torso_up();
                    });
                
                subscription_torso_down_ = create_subscription<std_msgs::msg::Empty>(
                    "start_torso_down", 
                    10, 
                    [this](std_msgs::msg::Empty::ConstSharedPtr msg)
                    {
                        RCLCPP_INFO(get_logger(), "Received start_navigation message.");
                        send_torso_down();
                    });
            }

            void send_navigation_goal_location()
            {
                navigation_.callLocation("basket");
            }

            void send_navigation_goal_pose()
            {
                navigation_.callPose(0.0, 0.0, 0.0);
            }

            void send_torso_up()
            {
                hardware_.moveTorso();
            }

            void send_torso_down()
            {
                hardware_.moveArm();
            }

        private:
            executor_server::ExecutorServer executor_server;

            navigation_client::NavigationClient navigation_;
            hardware_client::HardwareClient hardware_;

            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subcription_location_;
            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subcription_pose_;
            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_torso_up_;
            rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr subscription_torso_down_;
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