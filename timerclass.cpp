#include "timerclass.h"

TimerClass::TimerClass()
{
}

TimerClass::TimerClass(const TimerClass& other)
{
}

TimerClass::~TimerClass()
{
}

bool TimerClass::Initialize()
{
    INT64 frequency;

    // 초당 카운터 틱 수 조회 (고해상도 타이머 지원 여부 확인)
    QueryPerformanceFrequency((LARGE_INTEGER*)&frequency);
    if(frequency == 0) return false;

    m_frequency = (float)frequency;

    // 시작 시점 기록
    QueryPerformanceCounter((LARGE_INTEGER*)&m_startTime);
    return true;
}

void TimerClass::Frame()
{
    INT64 currentTime;
    INT64 elapsedTicks;

    QueryPerformanceCounter((LARGE_INTEGER*)&currentTime);

    elapsedTicks = currentTime - m_startTime;
    m_frameTime = (float)elapsedTicks / m_frequency;

    m_startTime = currentTime;
}

float TimerClass::GetTime()
{
    return m_frameTime;
}
