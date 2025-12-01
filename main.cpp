#include "logic.h"  
#include <thread>
#include <iostream>

using namespace std;

int main() {
    queue<int> q;
    mutex m;
    condition_variable not_full;
    condition_variable not_empty;
    bool done = false;

    thread producer(producer_coroutine,
        ref(q), ref(m),
        ref(not_full), ref(not_empty),
        ref(done));

    thread consumer(consumer_coroutine,
        ref(q), ref(m),
        ref(not_full), ref(not_empty),
        ref(done));

    producer.join();
    consumer.join();

    cout << "Demo finished.\n";
    return 0;
}

