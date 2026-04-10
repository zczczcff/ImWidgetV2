// Delegate.h - UE 风格委托
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"
#include <functional>
#include <map>

namespace ImWidgetV2
{

// ============================================================================
// 委托基础
// ============================================================================
class FDelegateBase
{
public:
    virtual ~FDelegateBase() = default;
    virtual void Execute() const = 0;
    virtual bool IsBound() const = 0;
    virtual void Unbind() = 0;
};

// ============================================================================
// 无参数委托
// ============================================================================
class FDelegate : public FDelegateBase
{
public:
    using FCallback = std::function<void()>;

    FDelegate() = default;
    explicit FDelegate(FCallback Callback) : m_Callback(Callback) {}

    void Bind(FCallback Callback) { m_Callback = Callback; }
    void Unbind() override { m_Callback = nullptr; }
    bool IsBound() const override { return m_Callback != nullptr; }

    void Execute() const override
    {
        if (m_Callback) m_Callback();
    }

    // 操作符重载
    void operator()() const { Execute(); }
    bool operator==(const FDelegate& Other) const { return &m_Callback == &Other.m_Callback; }

private:
    FCallback m_Callback;
};

// ============================================================================
// 单参数委托
// ============================================================================
template<typename ParamType>
class TDelegate_OneParam : public FDelegateBase
{
public:
    using FCallback = std::function<void(ParamType)>;

    TDelegate_OneParam() = default;
    explicit TDelegate_OneParam(FCallback Callback) : m_Callback(Callback) {}

    void Bind(FCallback Callback) { m_Callback = Callback; }
    void Unbind() override { m_Callback = nullptr; }
    bool IsBound() const override { return m_Callback != nullptr; }

    void Execute(ParamType Param) const
    {
        if (m_Callback) m_Callback(Param);
    }

    void operator()(ParamType Param) const { Execute(Param); }

private:
    FCallback m_Callback;
};

// ============================================================================
// 双参数委托
// ============================================================================
template<typename ParamType1, typename ParamType2>
class TDelegate_TwoParams : public FDelegateBase
{
public:
    using FCallback = std::function<void(ParamType1, ParamType2)>;

    TDelegate_TwoParams() = default;
    explicit TDelegate_TwoParams(FCallback Callback) : m_Callback(Callback) {}

    void Bind(FCallback Callback) { m_Callback = Callback; }
    void Unbind() override { m_Callback = nullptr; }
    bool IsBound() const override { return m_Callback != nullptr; }

    void Execute(ParamType1 P1, ParamType2 P2) const
    {
        if (m_Callback) m_Callback(P1, P2);
    }

    void operator()(ParamType1 P1, ParamType2 P2) const { Execute(P1, P2); }

private:
    FCallback m_Callback;
};

// ============================================================================
// 委托声明宏（简化版）
// ============================================================================
#define DECLARE_DELEGATE(DelegateName) using DelegateName = ImWidgetV2::FDelegate;
#define DECLARE_DELEGATE_OneParam(DelegateName, ParamType) using DelegateName = ImWidgetV2::TDelegate_OneParam<ParamType>;
#define DECLARE_DELEGATE_TwoParams(DelegateName, ParamType1, ParamType2) using DelegateName = ImWidgetV2::TDelegate_TwoParams<ParamType1, ParamType2>;

} // namespace ImWidgetV2
