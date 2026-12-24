#pragma once
#include <cassert>
#include <cstdio>
#include <stacktrace>

#include "vku/Log.h"

#define KILOBYTES(X) (X * 1024ULL)
#define MEGABYTES(X) (X * 1024ULL * 1024ULL)
#define GIGABYTES(X) (X * 1024ULL * 1024ULL * 1024ULL)

#define NORMAL_PRINT_CODE "\x1B[0m"
#define RED_PRINT_CODE "\x1B[31m"
#define GREEN_PRINT_CODE "\x1B[32m"
#define YELLOW_PRINT_CODE "\x1B[33m"
#define BLUE_PRINT_CODE "\x1B[34m"
#define MAGENTA_PRINT_CODE "\x1B[35m"
#define CYAN_PRINT_CODE "\x1B[36m"
#define WHITE_PRINT_CODE "\x1B[37m"

#define AXM_FLUSH_LOG() std::fflush(stdout)

#define AXM_LOG_INFO(...) ::vku::log::Info("Axiom", __VA_ARGS__);
#define AXM_LOG_WARN(...) ::vku::log::Warning("Axiom", __VA_ARGS__);
#define AXM_LOG_ERROR(...) ::vku::log::Error("Axiom", __VA_ARGS__);

#define AXM_STACK_TRACE() AXM_LOG_INFO("TRACE:\n{}\n", std::to_string(std::stacktrace::current()))
#define AXM_ASSERT(X, msg) VKU_ASSERT((X), msg)
#define AXM_ASSERT_NOT_REACHED()                                                                                       \
	AXM_ASSERT(false, "Should not be reached");                                                                        \
	AXM_STACK_TRACE()
