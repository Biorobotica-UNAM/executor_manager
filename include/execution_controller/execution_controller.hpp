#pragma once
// ----- ROS 2 Libraries -----
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

// ----- C++ Libraries -----
#include <condition_variable>
#include <thread>
#include <mutex>
#include <chrono>

#include "event_handler/event_handler.hpp"

// ----- Running states -----
enum class State
{
    INIT,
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
            ExecutionController(rclcpp::Node &node, event_handler::EventHandler &event_handler);      // Constructor
            ~ExecutionController();                       // Destructor
            
            void start();
            void stop();
            void wakeup();
            void execute();
        
        private:            
            // ----- Private Methods
            void run();
            
            // ----- Attributes -----
            rclcpp::Node* node_;
            event_handler::EventHandler* event_handler_;
            State state_;
            bool running_{false};
            bool ready_{false};
            std::mutex mutex_;
            std::condition_variable condition_variable_;
            std::thread worker_;
            std::once_flag init_flag_;
    };
}