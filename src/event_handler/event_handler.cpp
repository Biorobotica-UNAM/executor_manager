#include "event_handler/event_handler.hpp"

bool event_handler::EventHandler::push(Event event)
{
    {
        std::lock_guard<std::mutex> lock(this -> mutex_);
        if(this -> closed_)
            return false;
        event.sequence = this -> next_sequence_++;
        event.priority != event_handler::Priority::NORMAL ? this -> priority_tasks_.push_back(std::move(event)) : this -> tasks_.push_back(std::move(event));
    }
    this -> condition_variable_.notify_one();
    return true;
}

std::optional<event_handler::Event> event_handler::EventHandler::get_top()
{
    std::unique_lock<std::mutex> lock(this -> mutex_);
    
    this -> condition_variable_.wait(lock, [this]()
    {
        return  this -> closed_ ||
               !this -> priority_tasks_.empty() ||
               !this -> tasks_.empty();
    });
 
    if(this -> closed_)
    {
        return std::nullopt;    
    }

    if(!this -> priority_tasks_.empty())
    {
        Event current = std::move(this -> priority_tasks_.front());
        this -> priority_tasks_.pop_front();
        return current;
    }
    
    if(!this -> tasks_.empty())
    {
        Event current = std::move(this -> tasks_.front());
        tasks_.pop_front();
        return current;
    }

    return std::nullopt;
}

void event_handler::EventHandler::clear()
{
    std::lock_guard<std::mutex> lock(this -> mutex_);
    this -> tasks_.clear();
    this -> priority_tasks_.clear();
}

event_handler::EventHandler::~EventHandler()
{
    this -> shutdown();
}

void event_handler::EventHandler::shutdown()
{
    {
        std::lock_guard<std::mutex> lock(this->mutex_);
        this -> closed_ = true;
    }
    this -> condition_variable_.notify_all();
}