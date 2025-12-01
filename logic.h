#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>

using namespace std;

class WaitController {
public:
    WaitController(queue<int>& q, condition_variable& not_full);

    void wait_if_queue_too_big(unique_lock<mutex>& lock,
        size_t maxSize);

    void notify_not_full();

private:
    queue<int>& queue_;
    condition_variable& not_full_;
};

void producer_coroutine(queue<int>& q, mutex& m,
    condition_variable& not_full,
    condition_variable& not_empty,
    bool& done);

void consumer_coroutine(queue<int>& q, mutex& m,
    condition_variable& not_full,
    condition_variable& not_empty,
    bool& done);
