#pragma once
// ----- ROS 2 Libraries -----
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

// ----- ROS2 Messages -----


// ----- C++ Libraries -----
#include <condition_variable>
#include <thread>
#include <mutex>
#include <chrono>

// ----- Running states -----
enum class State
{
    IDLE,
    RUNNING,
    DONE
};


namespace execution_controller
{
    //----- Aliases -----
    
    class ExecutionController
    {
        public:
            // ----- Public Methods -----
            ExecutionController(rclcpp::Node &node);      // Constructor
            ~ExecutionController();                       // Destructor
            
            void start(void);
            void stop(void);
        
        private:            
            // ----- Private Methods
            void run(void);
            
            // ----- Attributes -----
            rclcpp::Node* node_;
            State state_;
            bool running_{false};
            std::mutex mutex_;
            std::condition_variable condition_variable_;
            std::thread worker_;
    };
}