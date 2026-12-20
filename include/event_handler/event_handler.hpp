#pragma once
// ----- Event Handler Library -----

// ----- C++ Libraries -----
#include <memory>
#include <string>
#include <sstream>
#include <queue>
#include <condition_variable>
#include <mutex>
#include <cstdint>
#include <optional>
#include <utility>

namespace event_handler
{
    enum class EventType
    {
        NEW_SKILL,
        OPERATION_ACCEPTED,
        OPERATION_REJECTED,
        OPERATION_FEEDBACK,
        OPERATION_RESULT,
        OPERATION_CANCEL_RESPONSE,
        CANCEL_REQUEST,
        TIMEOUT
    };

    enum class Priority
    {
        NORMAL,
        HIGH
    };

    enum class Origin
    {
        SKILL_SERVER,
        NAVIGATION_CLIENT,
        HRI_CLIENT,
        HARDWARE_CLIENT,
        VISION_CLIENT,
        MANIPULATION_CLIENT
    };

    struct Event
    {
        EventType event_type = EventType::TIMEOUT;
        Priority priority = Priority::NORMAL;
        uint64_t sequence = 0; 
        Origin origin = Origin::SKILL_SERVER;
    };
    
    class EventHandler
    {  
        public:
            ~EventHandler();
            bool push(Event event);
            std::optional<Event> get_top();
            void clear();
            void shutdown();

        private:
            std::deque<Event> tasks_;
            std::deque<Event> priority_tasks_;
            
            std::mutex mutex_;
            std::condition_variable condition_variable_;

            bool closed_{false};
            uint64_t next_sequence_ = 0;
    };


}