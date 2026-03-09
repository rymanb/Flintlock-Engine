//------------------------------------------------------------------------------
//
// File Name:	ThreadPool.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "ThreadPool.h"

// addapted from https://stackoverflow.com/questions/15752659/thread-pooling-in-c11

void ThreadPool::Start() {
    const uint32_t num_threads = std::thread::hardware_concurrency(); // Max # of threads the system supports
    //threads.resize(num_threads);
    for (uint32_t i = 0; i < num_threads; i++) {
		threads.emplace_back(std::thread(&ThreadPool::ThreadLoop, this));
    }

	// Initialize the jobs completed map
	for (uint32_t i = 0; i < num_threads; i++) {
		jobs_completed[threads.at(i).get_id()] = 1;
        threadIds[threads.at(i).get_id()] = i;
	}
}

#pragma optimize("", off)
void ThreadPool::ThreadLoop() {
    while (true) {
        std::function<void()> job;
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            mutex_condition.wait(lock, [this] {
                return !jobs.empty() || should_terminate;
                });
            if (should_terminate) {
                return;
            }
			jobs_completed[std::this_thread::get_id()] = 0;
            job = jobs.front();
            jobs.pop();
        }
        job();

		// Increment the number of jobs completed
		// make sure it is thread safe
		//while (jobs_completed_mutex.try_lock() == false) {}
        jobs_completed[std::this_thread::get_id()] = 1;
        //done++;
        //jobs_completed_mutex.unlock();
    }
}

void ThreadPool::QueueJob(const std::function<void()>& job, bool notify) 
{
    if (!notify)
    {
        std::unique_lock<std::mutex> lock(queue_mutex);
        jobs.push(job);

        mutex_condition.notify_one();
    }
    else
    {
        std::unique_lock<std::mutex> lock(queue_mutex);
        jobs.push(job);
    }
}


void ThreadPool::NotifyThreads()
{
	mutex_condition.notify_all();
}


bool ThreadPool::busy() {
    bool poolbusy;
    {
        std::unique_lock<std::mutex> lock(queue_mutex);
        poolbusy = jobs.size() > 0;
    }
    return poolbusy;
}


void ThreadPool::resetJobCount()
{
	for (auto& thread : threads)
	{
		jobs_completed[thread.get_id()] = 1;
	}

	done = 0;
}


bool ThreadPool::isPoolBusy()
{

    if (jobs.size() > 0) return true;

    for (auto& status : jobs_completed)
    {
        if (status.second == 0)
        {
            return true;
        }
    }

    return false;

}


int ThreadPool::GetThreadID(std::thread::id id)
{
	for (auto& thread : threadIds)
	{
		if (thread.first == id)
		{
			return thread.second;
		}
	}

	return -1;
}


void ThreadPool::Stop() {
    {
        std::unique_lock<std::mutex> lock(queue_mutex);
        should_terminate = true;
    }
    mutex_condition.notify_all();


    for (std::thread& active_thread : threads) {
        if (active_thread.joinable())
        {
            active_thread.join();

        }
    }
    threads.clear();
}