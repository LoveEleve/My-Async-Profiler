/*
 * My-Async-Profiler
 * 引擎实现 - 对标 async-profiler/src/engine.cpp
 */

#include "engine.h"


// 静态成员定义
volatile bool Engine::_enabled = false;

const Error Error::OK;
