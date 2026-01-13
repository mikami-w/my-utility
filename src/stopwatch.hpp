#ifndef UTILITY_STOPWATCH_HPP
#define UTILITY_STOPWATCH_HPP
#include "common.hpp"

#include <chrono>

MKM_NAMESPACE_BEGIN

class Stopwatch
{
public:
    using Clock = std::chrono::steady_clock;
    using TimePoint = std::chrono::time_point<Clock>;
    using Precision = std::chrono::nanoseconds; // 使用纳秒作为底层存储精度, 防止多次暂停恢复导致精度丢失

public:
    Stopwatch() = default;
    ~Stopwatch() = default;

    // 清零并重新开始
    void start()
    {
        m_accumulated = Precision::zero(); // 清空历史积累
        m_startTime = Clock::now();
        m_running = true;
    }

    // 暂停, 将当前流逝的时间保存到累加器中, 并停止运行状态
    void pause()
    {
        if (m_running) {
            auto now = Clock::now();
            m_accumulated += std::chrono::duration_cast<Precision>(now - m_startTime);
            m_running = false;
        }
    }

    // 恢复, 重新设定开始时间, 保持之前的 m_accumulated 不变
    void resume()
    {
        if (!m_running) {
            m_startTime = Clock::now();
            m_running = true;
        }
    }

    // 停止, 逻辑上等同于暂停, 但语义上表示结束
    void stop()
    {
        pause(); 
    }

    // 重置, 清空所有状态
    void reset()
    {
        m_running = false;
        m_accumulated = Precision::zero();
        m_startTime = {};
    }

    // 获取流逝时间
    template <typename Duration = std::chrono::milliseconds>
    [[nodiscard]] std::int64_t elapsed() const
    {
        // 基础时间是历史积累的时间
        auto total_duration = m_accumulated;
        
        // 如果正在运行, 需要加上“从上次开始(resume/start)到现在的增量”
        if (m_running) {
            total_duration += std::chrono::duration_cast<Precision>(Clock::now() - m_startTime);
        }

        return std::chrono::duration_cast<Duration>(total_duration).count();
    }

    // 辅助函数：判断是否正在运行
    [[nodiscard]] bool isRunning() const {
        return m_running;
    }

private:
    TimePoint m_startTime{};
    Precision m_accumulated{0}; // 新增：存储暂停前积累的总时长
    bool m_running = false;
};

MKM_NAMESPACE_END

#endif //UTILITY_STOPWATCH_HPP
