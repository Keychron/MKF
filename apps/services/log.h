/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __LOG_H__
#define __LOG_H__

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#if defined(CONFIG_A_CHERRYSH) && CONFIG_A_CHERRYSH
#include "shell.h"
#endif

#ifndef DBG_TAG
#define DBG_TAG ""
#endif

#define LOG_PRE
#define LOG_POST

// #define CONFIG_LOG_LEVEL 1

#if (CONFIG_LOG_LEVEL >= 0)
#if defined(CONFIG_LOG_NCOLOR) && CONFIG_LOG_NCOLOR
#define LOG_F(...) LOG_PRE printf("[F][" DBG_TAG "] " __VA_ARGS__) LOG_POST
#else
#define LOG_F(...)                                           \
    LOG_PRE printf("\033[35m[F][" DBG_TAG "] " __VA_ARGS__); \
    printf("\033[0m") LOG_POST
#endif
#define LOG_RF(...) LOG_PRE printf(__VA_ARGS__) LOG_POST
#else
#define LOG_F(...) ((void)0)
#define LOG_RF(...) ((void)0)
#endif

#if (CONFIG_LOG_LEVEL >= 1)
#if defined(CONFIG_LOG_NCOLOR) && CONFIG_LOG_NCOLOR
#define LOG_E(...) LOG_PRE printf("[E][" DBG_TAG "] " __VA_ARGS__) LOG_POST
#else
#define LOG_E(...)                                           \
    LOG_PRE printf("\033[31m[E][" DBG_TAG "] " __VA_ARGS__); \
    printf("\033[0m") LOG_POST
#endif
#define LOG_RE(...) LOG_PRE printf(__VA_ARGS__) LOG_POST
#else
#define LOG_E(...) ((void)0)
#define LOG_RE(...) ((void)0)
#endif

#if (CONFIG_LOG_LEVEL >= 2)
#if defined(CONFIG_LOG_NCOLOR) && CONFIG_LOG_NCOLOR
#define LOG_W(...) LOG_PRE printf("[W][" DBG_TAG "] " __VA_ARGS__) LOG_POST
#else
#define LOG_W(...)                                           \
    LOG_PRE printf("\033[33m[W][" DBG_TAG "] " __VA_ARGS__); \
    printf("\033[0m") LOG_POST
#endif
#define LOG_RW(...) LOG_PRE printf(__VA_ARGS__) LOG_POST
#else
#define LOG_W(...) ((void)0)
#define LOG_RW(...) ((void)0)
#endif

#if (CONFIG_LOG_LEVEL >= 3)
#if defined(CONFIG_LOG_NCOLOR) && CONFIG_LOG_NCOLOR
#define LOG_I(...) LOG_PRE printf("[I][" DBG_TAG "] " __VA_ARGS__) LOG_POST
#else
#define LOG_I(...)                                           \
    LOG_PRE printf("\033[32m[I][" DBG_TAG "] " __VA_ARGS__); \
    printf("\033[0m") LOG_POST
#endif
#define LOG_RI(...) LOG_PRE printf(__VA_ARGS__) LOG_POST
#else
#define LOG_I(...) ((void)0)
#define LOG_RI(...) ((void)0)
#endif

#if (CONFIG_LOG_LEVEL >= 4)
#if defined(CONFIG_LOG_NCOLOR) && CONFIG_LOG_NCOLOR
#define LOG_D(...) LOG_PRE printf("[D][" DBG_TAG "] " __VA_ARGS__) LOG_POST
#else
#define LOG_D(...) LOG_PRE printf("\033[0m[D][" DBG_TAG "] " __VA_ARGS__) LOG_POST
#endif
#define LOG_RD(...) LOG_PRE printf(__VA_ARGS__) LOG_POST
#else
#define LOG_D(...) ((void)0)
#define LOG_RD(...) ((void)0)
#endif

#if (CONFIG_LOG_LEVEL >= 5)
#if defined(CONFIG_LOG_NCOLOR) && CONFIG_LOG_NCOLOR
#define LOG_T(...) LOG_PRE printf("[T][" DBG_TAG "] " __VA_ARGS__) LOG_POST
#else
#define LOG_T(...) LOG_PRE printf("\033[0m[T][" DBG_TAG "] " __VA_ARGS__) LOG_POST
#endif
#define LOG_RT(...) LOG_PRE printf(__VA_ARGS__) LOG_POST
#else
#define LOG_T(...) ((void)0)
#define LOG_RT(...) ((void)0)
#endif

extern void error_handler(void);

#if defined(CONFIG_LOG_NCOLOR) && CONFIG_LOG_NCOLOR
#define ASSERT_EXPR
#define ASSERT_VALUE
#define ASSERT_RESET
#else
#define ASSERT_EXPR "\033[0;34;1m"
#define ASSERT_VALUE "\033[0;1m"
#define ASSERT_RESET "\033[0m"
#endif

#ifdef CONFIG_ASSERT_DISABLE

#define KBD_CALL_ERROR() error_handler()
#define KBD_ASSERT_PARAM_MESSAGE(x, ...) ((void)(0))
#define KBD_ASSERT_FUNC_MESSAGE(x, ...) ((void)(x))
#define KBD_ASSERT_ZERO_PARAM_MESSAGE(x, ...) ((void)(0))
#define KBD_ASSERT_ZERO_FUNC_MESSAGE(x, ...) ((void)(x))
#define KBD_ASSERT_EQUAL_PARAM_MESSAGE(val, x, ...) ((void)(0))
#define KBD_ASSERT_EQUAL_FUNC_MESSAGE(val, x, ...) \
    ((void)(val));                                 \
    ((void)(x))

#else

#define KBD_CALL_ERROR()                    \
    do                                      \
    {                                       \
        printf("(Call Error Handler)\r\n"); \
        error_handler();                    \
    } while (0)

#define KBD_ASSERT_PARAM_MESSAGE(x, ...)                                            \
    do                                                                              \
    {                                                                               \
        if ((uint32_t)(x) == 0)                                                     \
        {                                                                           \
            printf(__VA_ARGS__);                                                    \
            printf(" at %s:%d\r\n", __FILE__, __LINE__);                            \
            printf(" " ASSERT_EXPR #x ASSERT_VALUE " = false" ASSERT_RESET "\r\n"); \
            error_handler();                                                        \
        }                                                                           \
    } while (0)

#define KBD_ASSERT_FUNC_MESSAGE(x, ...)                                             \
    do                                                                              \
    {                                                                               \
        if ((uint32_t)(x) == 0)                                                     \
        {                                                                           \
            printf(__VA_ARGS__);                                                    \
            printf(" at %s:%d\r\n", __FILE__, __LINE__);                            \
            printf(" " ASSERT_EXPR #x ASSERT_VALUE " = false" ASSERT_RESET "\r\n"); \
            error_handler();                                                        \
        }                                                                           \
    } while (0)

#define KBD_ASSERT_ZERO_PARAM_MESSAGE(x, ...)                                        \
    do                                                                               \
    {                                                                                \
        int _x = (int)(x);                                                           \
        if (!_x == 0)                                                                \
        {                                                                            \
            printf(__VA_ARGS__);                                                     \
            printf(" at %s:%d\r\n", __FILE__, __LINE__);                             \
            printf(" " ASSERT_EXPR #x ASSERT_VALUE " = %d" ASSERT_RESET "\r\n", _x); \
            error_handler();                                                         \
        }                                                                            \
    } while (0)

#define KBD_ASSERT_ZERO_FUNC_MESSAGE(x, ...)                                         \
    do                                                                               \
    {                                                                                \
        int _x = (int)(x);                                                           \
        if (!_x == 0)                                                                \
        {                                                                            \
            printf(__VA_ARGS__);                                                     \
            printf(" at %s:%d\r\n", __FILE__, __LINE__);                             \
            printf(" " ASSERT_EXPR #x ASSERT_VALUE " = %d" ASSERT_RESET "\r\n", _x); \
            error_handler();                                                         \
        }                                                                            \
    } while (0)

#define KBD_ASSERT_EQUAL_PARAM_MESSAGE(val, x, ...)                                                                               \
    do                                                                                                                            \
    {                                                                                                                             \
        int _val = (int)(val);                                                                                                    \
        int _x = (int)(x);                                                                                                        \
        if (_val != _x)                                                                                                           \
        {                                                                                                                         \
            printf(__VA_ARGS__);                                                                                                  \
            printf(" at %s:%d\r\n", __FILE__, __LINE__);                                                                          \
            printf(" " ASSERT_EXPR #val " == " #x ASSERT_VALUE " but " #val " = %d , " #x " = %d" ASSERT_RESET "\r\n", _val, _x); \
            error_handler();                                                                                                      \
        }                                                                                                                         \
    } while (0)

#define KBD_ASSERT_EQUAL_FUNC_MESSAGE(val, x, ...)                                                                                \
    do                                                                                                                            \
    {                                                                                                                             \
        int _val = (int)(val);                                                                                                    \
        int _x = (int)(x);                                                                                                        \
        if (_val != _x)                                                                                                           \
        {                                                                                                                         \
            printf(__VA_ARGS__);                                                                                                  \
            printf(" at %s:%d\r\n", __FILE__, __LINE__);                                                                          \
            printf(" " ASSERT_EXPR #val " == " #x ASSERT_VALUE " but " #val " = %d , " #x " = %d" ASSERT_RESET "\r\n", _val, _x); \
            error_handler();                                                                                                      \
        }                                                                                                                         \
    } while (0)

#endif

#define KBD_ASSERT_TRUE_PARAM_MESSAGE KBD_ASSERT_PARAM_MESSAGE
#define KBD_ASSERT_TRUE_FUNC_MESSAGE KBD_ASSERT_FUNC_MESSAGE
#define KBD_ASSERT_FALSE_PARAM_MESSAGE KBD_ASSERT_ZERO_PARAM_MESSAGE
#define KBD_ASSERT_FALSE_FUNC_MESSAGE KBD_ASSERT_ZERO_FUNC_MESSAGE

#define KBD_ASSERT_PARAM(x) KBD_ASSERT_PARAM_MESSAGE(x, "Assertion Failed")
#define KBD_ASSERT_FUNC(x) KBD_ASSERT_FUNC_MESSAGE(x, "Assertion Failed")
#define KBD_ASSERT_TRUE_PARAM(x) KBD_ASSERT_TRUE_PARAM_MESSAGE(x, "Assertion TRUE Failed")
#define KBD_ASSERT_TRUE_FUNC(x) KBD_ASSERT_TRUE_FUNC_MESSAGE(x, "Assertion TRUE Failed")
#define KBD_ASSERT_FALSE_PARAM(x) KBD_ASSERT_FALSE_PARAM_MESSAGE(x, "Assertion FALSE Failed")
#define KBD_ASSERT_FALSE_FUNC(x) KBD_ASSERT_FALSE_FUNC_MESSAGE(x, "Assertion FALSE Failed")
#define KBD_ASSERT_ZERO_PARAM(x) KBD_ASSERT_ZERO_PARAM_MESSAGE(x, "Assertion ZERO Failed")
#define KBD_ASSERT_ZERO_FUNC(x) KBD_ASSERT_ZERO_FUNC_MESSAGE(x, "Assertion ZERO Failed")
#define KBD_ASSERT_EQUAL_PARAM(val, x) KBD_ASSERT_EQUAL_PARAM_MESSAGE(val, x, "Assertion EQUAL Failed")
#define KBD_ASSERT_EQUAL_FUNC(val, x) KBD_ASSERT_EQUAL_FUNC_MESSAGE(val, x, "Assertion EQUAL Failed")
#define KBD_STATIC_ASSERT _Static_assert

#endif
