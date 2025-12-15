#pragma once

// Transitional header for users that are not yet on C++20 modules.
//
// The module form lives in: converge-core/modules/converge.infrastructure.ixx

#if CONVERGE_USE_MODULES
import converge.infrastructure;
#else

#include <coroutine>
#include <exception>
#include <string>
#include <type_traits>
#include <utility>

#include "converge/types.hpp"

namespace converge::services {

    template <typename T>
    struct Task {
        struct promise_type {
            T value{};
            std::exception_ptr ep;

            Task get_return_object() noexcept { return Task{this}; }
            std::suspend_never initial_suspend() noexcept { return {}; }
            std::suspend_never final_suspend() noexcept { return {}; }

            void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
                value = std::move(v);
            }

            void unhandled_exception() noexcept {
                ep = std::current_exception();
            }
        };

        promise_type* promise = nullptr;

        explicit Task(promise_type* p) noexcept : promise(p) {}

        [[nodiscard]] T get_result() {
            if (promise && promise->ep) {
                std::rethrow_exception(promise->ep);
            }
            return promise ? promise->value : T{};
        }

        [[nodiscard]] bool await_ready() const noexcept { return true; }
        void await_suspend(std::coroutine_handle<>) noexcept {}
        [[nodiscard]] T await_resume() { return get_result(); }
    };

    class INetworkClient {
    public:
        virtual ~INetworkClient() = default;
        virtual Task<std::string> get_async(const std::string& url) = 0;
    };

    class ISecureStorage {
    public:
        virtual ~ISecureStorage() = default;
        virtual bool save_token(const std::string& key, const std::string& token) = 0;
        virtual std::string load_token(const std::string& key) = 0;
    };

} // namespace converge::services

#endif
