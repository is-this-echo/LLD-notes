/* Debjyoti Ghosh*/
#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma")
#pragma GCC optimize("unroll-loops")
#include<bits/stdc++.h>
using namespace std;

#define fastio() ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL)
#define ll long long
#define INF 2e18
#define PI 3.1415926535897932384626
#define mod 998244353
#define f first
#define s second 

double eps = 1e-12;

ll gcd(ll a, ll b) {if (b > a) {return gcd(b, a);} if (b == 0) {return a;} return gcd(b, a % b);}
void google(int t) {cout << "Case #" << t << ": ";}
 
/*
Design Multi-Module Logging Framework There are controllers which has module 1, module2, module 3,
need to design logging capability framework for the complete system. 
When module1/2/3 has done some activity it will send log data to your framework
and framework should log to a file/any tool as a stream.
Three threads one writing to the buffer,your framework thread is reading it and ack when it is written to the file/tool.
Need to write a code write a three-thread and data should be exchanged b/w all these 3 threads and basically a R/W operation.


Components
-----------
Modules (Producers)
- module1 / module2 / module3
- Generate log events

Logging Framework (Buffer + Worker Thread)
- Receives logs
- Stores in buffer (queue)
- Dedicated thread consumes and writes

Sink (File / Tool)
- Final destination (file, stdout, ELK, etc.)

Ack Mechanism
- Producer gets acknowledgment after log is written


Design Pattern Mapping
----------------------
Producer-Consumer → Modules → Queue → Logger thread
Observer (optional) → multiple sinks
Strategy Pattern → different log sinks (file / console / network)
Thread-safe Queue → core piece

*/

enum class LogLevel
{
    META,
    DEBUG,
    INFO,
    WARN,
    CRIT,
    ERROR
};

struct LogMessage
{
    std::string msg;
    LogLevel level;
    std::chrono::system_clock::time_point timestamp;
    std::promise<void> ack;
};

template<typename T>
class ThreadSafeQueue
{
private:
    std::queue<T> q;
    std::mutex mtx;
    std::condition_variable cv;

public:
    void push(T val)
    {
        {
            std::lock_guard<std::mutex> lock(mtx);
            q.push(std::move(val));
        }
        cv.notify_one();
    }

    T pop()
    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [&] { return !q.empty(); });

        T val = std::move(q.front());
        q.pop();
        return val;
    }
};

class Logger
{
public:
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static Logger& getInstance()
    {
        static Logger instance;
        return instance;
    }

    ~Logger()
    {
        stop = true;

        // unblock threads
        bufferQueue.push(LogMessage{});
        writeQueue.push(LogMessage{});

        if (loggerThread.joinable()) loggerThread.join();
        if (writerThread.joinable()) writerThread.join();
    }

    void setLogLevel(LogLevel level)
    {
        currentLevel = level;
    }

    std::future<void> log(LogLevel level, const std::string& msg)
    {
        if (level < currentLevel)
        {
            std::promise<void> dummy;
            dummy.set_value();
            return dummy.get_future();
        }

        LogMessage logMsg;
        logMsg.msg = msg;
        logMsg.level = level;
        logMsg.timestamp = std::chrono::system_clock::now();

        auto fut = logMsg.ack.get_future();
        bufferQueue.push(std::move(logMsg));

        return fut;
    }

private:
    Logger()
    {
        loggerThread = std::thread(&Logger::processLogs, this);
        writerThread = std::thread(&Logger::writeLogs, this);

        /*
        Producer Thread        Logger Thread         Writer Thread
            |                      |                     |
            |-- promise ---------> |                     |
            |   (inside msg)       |                     |
            |                      |                     |
            |---- future --------> |                     |
            |                      |                     |
            |                 processing                 |
            |                      |                     |
            |                      |----> write log ---> |
            |                      |                     |
            |<------ unblocks -----| set_value()         |
        */
    }

    std::string levelToString(LogLevel level)
    {
        switch (level)
        {
            case LogLevel::DEBUG: return "DEBUG";
            case LogLevel::INFO:  return "INFO";
            case LogLevel::WARN:  return "WARN";
            case LogLevel::ERROR: return "ERROR";
        }
        return "UNKNOWN";
    }

    std::string formatTimestamp(std::chrono::system_clock::time_point tp)
    {
        auto t = std::chrono::system_clock::to_time_t(tp);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M:%S");
        return ss.str();
    }

    void processLogs()
    {
        while (!stop)
        {
            auto logMsg = bufferQueue.pop();
            if (stop) break;

            // Format log
            std::stringstream formatted;
            formatted << "[" << formatTimestamp(logMsg.timestamp) << "] "
                      << "[" << levelToString(logMsg.level) << "] "
                      << logMsg.msg;

            logMsg.msg = formatted.str();
            writeQueue.push(std::move(logMsg));
        }
    }

    void writeLogs()
    {
        while (!stop)
        {
            auto logMsg = writeQueue.pop();
            if (stop) break;

            // Simulate writing (file/console)
            std::cout << logMsg.msg << std::endl;
            // ACK after write
            logMsg.ack.set_value();
        }
    }

    std::atomic<bool> stop{false};
    LogLevel currentLevel = LogLevel::DEBUG;
    std::thread loggerThread, writerThread;
    ThreadSafeQueue<LogMessage> bufferQueue, writeQueue;
};


void moduleTask(int id)
{
    Logger& logger = Logger::getInstance();

    for (int i = 0; i < 5; i++)
    {
        auto fut = logger.log(LogLevel::INFO,
            "Module " + std::to_string(id) + " log " + std::to_string(i));

        fut.get(); // wait for ACK
        std::cout << "ACK received for Module " << id << std::endl;
    }
}

int main()
{
    fastio();

    Logger& logger = Logger::getInstance();
    logger.setLogLevel(LogLevel::DEBUG);

    std::thread t1(moduleTask, 1);
    std::thread t2(moduleTask, 2);
    std::thread t3(moduleTask, 3);

    t1.join();
    t2.join();
    t3.join();

    /*
        Logger (Singleton) → Entry point
        ThreadSafeQueue → Buffer
        Worker Threads
        Processing thread
        Writer thread
        LogMessage → carries data + ACK

        Module Threads
            ↓
        Logger::getInstance().log()
            ↓
        [bufferQueue]
            ↓ (logger thread)
        [writeQueue]
            ↓ (writer thread)
        File / Sink
            ↓
        ACK via promise
    */
    return 0;
}