#include "logic.h"
#include <iostream>
#include <random>
#include <thread>
#include <chrono>

using namespace std;

WaitController::WaitController(queue<int>& q, condition_variable& not_full)
    : queue_(q), not_full_(not_full)
{
}

void WaitController::wait_if_queue_too_big(unique_lock<mutex>& lock, size_t maxSize)
{
    not_full_.wait(lock, [&]()
        {
            return queue_.size() <= maxSize;
        });
}

void WaitController::notify_not_full()
{
    not_full_.notify_one();
}

void producer_coroutine(queue<int>& q, mutex& m, condition_variable& not_full, condition_variable& not_empty, bool& done)
{
    WaitController controller(q, not_full);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 256);
    const int count_to_generate = 100;

    for (int i = 0; i < count_to_generate; ++i)
    {
        int value = dist(gen);

        {
            unique_lock<mutex> lock(m);
            controller.wait_if_queue_too_big(lock, 32);
            q.push(value);
            cout << "[producer] generated " << value
                << ", queue size = " << q.size() << '\n';
        }

        not_empty.notify_one();
        this_thread::sleep_for(chrono::milliseconds(50));
    }

    {
        lock_guard<mutex> lock(m);
        done = true;
    }
    not_empty.notify_all();
}

void consumer_coroutine(queue<int>& q, mutex& m,
    condition_variable& not_full,
    condition_variable& not_empty,
    bool& done) {
    while (true) {
        int value = 0;

        {
            unique_lock<mutex> lock(m);
            not_empty.wait(lock, [&]() {
                return !q.empty() || done;
                });

            if (q.empty() && done) break;

            value = q.front();
            q.pop();
            cout << "   [consumer] got " << value
                << ", queue size = " << q.size() << '\n';
        }

        not_full.notify_one();
        this_thread::sleep_for(chrono::milliseconds(120));
    }
}

