#pragma once
// ----- Executor Manager action -----

// ----- ROS 2 Libraries -----
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"

// ----- ROS 2 Messages -----
#include "std_msgs/msg/empty.hpp"


// ***** Own classes *****

// ----- Execution controller -----
#include "execution_controller/execution_controller.hpp"

// ----- Event Handler -----
#include "event_handler/event_handler.hpp"

// ----- Action server for skills -----
#include "executor_server/executor_server.hpp"

// ----- Module Client Libraries -----
#include "module_client/navigation_client.hpp"
#include "module_client/hardware_client.hpp"

// ----- C++ Libraries -----
#include <memory>
#include <string>
#include <sstream>
#include <algorithm>
#include <chrono>
#include <optional>

namespace executor_manager
{
    // ----- Aliases -----

    class ExecutorManager
    {
        ExecutorManager();
    };
}