//------------------------------------------------------------------------------
//
// File Name:	ThreadPool.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include <mutex>
#include <queue>
#include <atomic>

// addapted from https://stackoverflow.com/questions/15752659/thread-pooling-in-c11

class ThreadPool {
public:
    void Start();
    void QueueJob(const std::function<void()>& job, bool notify = false);
    void NotifyThreads();
    void Stop();
    bool busy();

    void resetJobCount();
    bool isPoolBusy();

    int GetThreadID(std::thread::id id);

    std::atomic<int> done = 0;

private:
    void ThreadLoop();

    bool should_terminate = false;           // Tells threads to stop looking for jobs
    std::mutex queue_mutex;                  // Prevents data races to the job queue
    std::condition_variable mutex_condition; // Allows threads to wait on new jobs or termination 
    std::vector<std::thread> threads;
    std::queue<std::function<void()>> jobs;

	std::unordered_map<std::thread::id, int> jobs_completed;
    std::unordered_map<std::thread::id, int> threadIds;
	std::mutex jobs_completed_mutex;
};