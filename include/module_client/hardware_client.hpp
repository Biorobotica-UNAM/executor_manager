#pragma once
// ----- ROS 2 Libraries -----
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

// ----- ROS2 Messages -----

// ----- Hardware Interface -----
#include "hardware_manager/action/execute.hpp"


namespace hardware_client
{
    //----- Aliases -----
    using Hardware = hardware_manager::action::Execute;
    using GoalHandle = rclcpp_action::ClientGoalHandle<Hardware>;

    class HardwareClient
    {
        // ----- Methods -----
        public:
            explicit HardwareClient(rclcpp::Node& node);                // Constructor
            void moveTorso();                                           // Move torso method
            void moveArm();                                             // Move arm method
            void checkDoor();                                           // Check door status method (open/close)

        // ----- Attributes -----
        private:                                                         
            rclcpp::Node* node_;                                        // Node pointer
            rclcpp_action::Client<Hardware>::SharedPtr client_;         // Action client
            rclcpp_action::Client<Hardware>::SendGoalOptions options_;  // Action callbacks (goal, feedback, status)
            rclcpp::TimerBase::SharedPtr timer_;                        // Timer to check if action server is already
            Hardware::Goal goal_;                                       // Goal
    };
}