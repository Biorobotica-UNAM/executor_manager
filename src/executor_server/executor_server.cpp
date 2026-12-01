// ----- Executor Server library -----
#include "executor_server/executor_server.hpp"

// ----- ExecutorServer constructor -----
executor_server::ExecutorServer::ExecutorServer(rclcpp::Node& node)
{
    this -> node_   = &node;
    this -> server_ = rclcpp_action::create_server<Executor>(
        this->node_,
        "skill",
        std::bind(&executor_server::ExecutorServer::handle_goal,     this, _1, _2),
        std::bind(&executor_server::ExecutorServer::handle_cancel,   this, _1),
        std::bind(&executor_server::ExecutorServer::handle_accepted, this, _1)
    );
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Skill server already!");
}

// ----- Goal Callback -----
rclcpp_action::GoalResponse executor_server::ExecutorServer::handle_goal(
    const rclcpp_action::GoalUUID& uuid,
    std::shared_ptr<const Executor::Goal> goal)
{
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Skill %s accepted", goal->skill.action.c_str());
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

// ----- Cancel Callback -----
rclcpp_action::CancelResponse executor_server::ExecutorServer::handle_cancel(
    const std::shared_ptr<GoalHandle> goal_handle)
    
{
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Skill cancel request");
    return rclcpp_action::CancelResponse::ACCEPT;
}

// ----- Accepted Callback -----
void executor_server::ExecutorServer::handle_accepted(
    const std::shared_ptr<GoalHandle> goal_handle)
{
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Executing Skill");
    std::thread(&executor_server::ExecutorServer::execute, this, goal_handle).detach();     // Execute thread
}

// ----- Execute thread -----
void executor_server::ExecutorServer::execute(const std::shared_ptr<GoalHandle> goal_handle)
{
    auto result = std::make_shared<Executor::Result>();                 // This result is neccesary for end callback
    for(int i = 0; i < 5; i++)
    {
        if(goal_handle->is_canceling())
        {
            goal_handle->canceled(result);
            return;
        }
        RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Skill: %i", i);
    }
    if(goal_handle->is_canceling())
    {
        goal_handle -> canceled(result);
        return;
    }

    goal_handle->succeed(result);
    RCLCPP_INFO(this->node_->get_logger(), "ExecutorManager -> Skill completed");
}