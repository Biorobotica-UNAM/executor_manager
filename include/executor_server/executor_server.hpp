#pragma once
// ----- ROS 2 Libraries -----
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

// ----- ROS2 Messages -----

// ----- Executor Interface -----
#include "executor_interfaces/action/skill.hpp"

// ----- C++ Libraries -----
#include <functional>
#include <thread>



namespace executor_server
{
    //----- Aliases -----
    using Executor = executor_interfaces::action::Skill;
    using GoalHandle = rclcpp_action::ServerGoalHandle<Executor>;
    // ----- Placeholders -----
    using std::placeholders::_1;
    using std::placeholders::_2;

    class ExecutorServer
    {
        // ----- Public Methods -----
        public:
            explicit ExecutorServer(rclcpp::Node& node);    // Constructor

        private:                                                         
            // ----- Action server callbacks -----
            rclcpp_action::GoalResponse handle_goal(                    // Goal Callback
                const rclcpp_action::GoalUUID& uuid,
                std::shared_ptr<const Executor::Goal> goal);              
            
            rclcpp_action::CancelResponse handle_cancel(                // Cancel Callback
                const std::shared_ptr<GoalHandle> goal_handle);         
            
            void handle_accepted(                                       // Accepted Callback
                const std::shared_ptr<GoalHandle> goal_handle);        

            // ----- Execution thread -----
            void execute(const std::shared_ptr<GoalHandle> goal_handle);
            
            // ----- Attributes -----
            rclcpp::Node* node_;                                        // Node pointer
            rclcpp_action::Server<Executor>::SharedPtr server_;         // Action server
            rclcpp_action::Client<Executor>::SendGoalOptions options_;  // Action callbacks (goal, feedback, status)
            rclcpp::TimerBase::SharedPtr timer_;                        // Timer to check if action server is already
            Executor::Goal goal_;                                       // Goal
    };
}