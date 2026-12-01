#pragma once
// ----- ROS 2 libraries -----
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

// ----- ROS2 Messages -----
#include <geometry_msgs/msg/point_stamped.hpp>

// ----- C++ Libraries -----
#include <string>
#include <cmath>

// ----- Navigation Interface -----
#include "navigation_manager/action/navigate.hpp"


namespace navigation_client
{
    //----- Aliases -----
    using Navigation = navigation_manager::action::Navigate;
    using GoalHandle = rclcpp_action::ClientGoalHandle<Navigation>;

    class NavigationClient
    {
        // ----- Methods -----
        public:
            explicit NavigationClient(rclcpp::Node& node);                  // Constructor
            void callLocation(std::string location);                                            // Go location by cardinates method
            void callPose(float x, float y, float yaw);                                        // Go location by name method

        // ----- Attributes -----
        private:
            rclcpp::Node* node_;                                            // Node pointer
            rclcpp_action::Client<Navigation>::SharedPtr client_;           // Action client
            rclcpp_action::Client<Navigation>::SendGoalOptions options_;    // Action callbacks (goal, feedback, result)
            rclcpp::TimerBase::SharedPtr timer_;                            // Time to check if action server is already
            Navigation::Goal goal_;                                         // Goal
    };

}