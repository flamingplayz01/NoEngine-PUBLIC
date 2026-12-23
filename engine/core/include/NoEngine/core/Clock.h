#pragma once
#include <algorithm>
#include <iostream>


namespace NoEngine {
	class Clock {
	public:
		static void Tick(double time) {
			if (!m_HasLast) {
				// First frame
				m_lastTime = time;
				m_HasLast = true;
				m_DeltaTime = 0;
				return;
			}
			double rawDelta = time - m_lastTime;
			m_lastTime = time;
			rawDelta = std::clamp(rawDelta, 0.0, m_MaxFrameTime);
			double scaledDelta = rawDelta * m_TimeScale;
			m_DeltaTime = scaledDelta;
			m_Accumulator += scaledDelta;
			m_TotalTime += scaledDelta;
			m_FrameCount += 1;

			if (rawDelta > 0.0) {
				m_FPS = 1.0 / rawDelta;
				m_FpsAccumulator += rawDelta;
				m_FpsFrameCount++;

				// Update average FPS every second
				if (m_FpsAccumulator >= 1.0) {
					m_AverageFPS =
						m_FpsFrameCount / m_FpsAccumulator;

					m_FpsAccumulator = 0.0;
					m_FpsFrameCount = 0;
				}
			}
		};
		static bool ConsumeFixedStep() {
			if (m_Accumulator >= m_FixedStep) {
				m_Accumulator -= m_FixedStep;
				return true;
			}
			return false;
		};
		static double Alpha() {
			return m_Accumulator / m_FixedStep;
		}


		static double GetDeltaTime() {
			return m_DeltaTime;
		};
		static const double GetTotalTime() {
			return m_TotalTime;
		}
		static const double GetFixedStep() {
			return m_FixedStep;
		}

		static int GetFrameCount() {
			return m_FrameCount;
		}
		static double GetFPS() {
			return m_FPS;
		}
		static double GetAverageFPS() {
			return m_AverageFPS;
		}

		static void SetTimeScale(double scale) {
			m_TimeScale = scale;
		}
		static void SetFixedStep(double step) {
			if (step > 0.0) {
				m_FixedStep = step;
			}
		}
	private:
		// Clock Settings
		inline static int m_TimeScale = 1;
		inline static double m_MaxFrameTime = 0.25;
		inline static double m_FixedStep = 1.0 / 60.0;

		// States
		inline static double m_lastTime = 0.0;
		inline static bool m_HasLast = false; // first frame?
		inline static double m_DeltaTime = 0.0;
		inline static double m_Accumulator = 0.0; // time owed
		inline static double m_TotalTime = 0.0;

		inline static int m_FrameCount = 0;
		inline static double m_FPS = 0.0;
		inline static double m_AverageFPS = 0.0;
		inline static double m_FpsAccumulator = 0.0;
		inline static uint64_t m_FpsFrameCount = 0;
	};
}