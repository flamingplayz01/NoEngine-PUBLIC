#pragma once

#include <algorithm>
#include <cstdint>

namespace NoEngine {
    class Clock {
    public:
        explicit Clock(double fixedStep = 1.0 / 60.0, double maxFrameTime = 0.25)
            : m_FixedStep(fixedStep), m_MaxFrameTime(maxFrameTime) {
        }

        void Tick(double time) {
            if (!m_HasLast) {
                // First frame
                m_LastTime = time;
                m_HasLast = true;
                m_DeltaTime = 0.0;
                return;
            }

            double rawDelta = time - m_LastTime;
            m_LastTime = time;

            rawDelta = std::clamp(rawDelta, 0.0, m_MaxFrameTime);

            double scaledDelta = rawDelta * m_TimeScale;

            m_DeltaTime = scaledDelta;
            m_Accumulator += scaledDelta;
            m_TotalTime += scaledDelta;
            m_FrameCount++;

            if (rawDelta > 0.0) {
                m_FPS = 1.0 / rawDelta;
                m_FpsAccumulator += rawDelta;
                m_FpsFrameCount++;

                // Update average FPS every second
                if (m_FpsAccumulator >= 1.0) {
                    m_AverageFPS =
                        static_cast<double>(m_FpsFrameCount) / m_FpsAccumulator;

                    m_FpsAccumulator = 0.0;
                    m_FpsFrameCount = 0;
                }
            }
        }
        bool ConsumeFixedStep() {
            if (m_Accumulator >= m_FixedStep) {
                m_Accumulator -= m_FixedStep;
                return true;
            }

            return false;
        }
        double Alpha() const {
            return m_Accumulator / m_FixedStep;
        }

        double GetDeltaTime() const {
            return m_DeltaTime;
        }
        double GetTotalTime() const {
            return m_TotalTime;
        }
        double GetFixedStep() const {
            return m_FixedStep;
        }

        std::uint64_t GetFrameCount() const {
            return m_FrameCount;
        }
        double GetFPS() const {
            return m_FPS;
        }
        double GetAverageFPS() const {
            return m_AverageFPS;
        }

        void SetTimeScale(double scale) {
            m_TimeScale = scale;
        }

    private:
        // Clock Settings
        double m_TimeScale = 1.0;
        double m_MaxFrameTime = 0.25;
        double m_FixedStep;

        // State
        double m_LastTime = 0.0;
        bool m_HasLast = false;
        double m_DeltaTime = 0.0;
        double m_Accumulator = 0.0;
        double m_TotalTime = 0.0;

        std::uint64_t m_FrameCount = 0;
        double m_FPS = 0.0;
        double m_AverageFPS = 0.0;
        double m_FpsAccumulator = 0.0;
        std::uint64_t m_FpsFrameCount = 0;
    };

}
