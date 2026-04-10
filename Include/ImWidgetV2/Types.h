// Types.h - 基础类型定义
#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <algorithm>

namespace ImWidgetV2
{

// ============================================================================
// 基础类型别名
// ============================================================================
using int8 = int8_t;
using int16 = int16_t;
using int32 = int32_t;
using int64 = int64_t;
using uint8 = uint8_t;
using uint16 = uint16_t;
using uint32 = uint32_t;
using uint64 = uint64_t;
using float32 = float;
using float64 = double;

// ============================================================================
// 向量类型
// ============================================================================
struct FVector2
{
    float X, Y;

    FVector2() : X(0), Y(0) {}
    FVector2(float InX, float InY) : X(InX), Y(InY) {}

    FVector2 operator+(const FVector2& V) const { return FVector2(X + V.X, Y + V.Y); }
    FVector2 operator-(const FVector2& V) const { return FVector2(X - V.X, Y - V.Y); }
    FVector2 operator*(float S) const { return FVector2(X * S, Y * S); }

    bool operator==(const FVector2& V) const { return X == V.X && Y == V.Y; }
};

struct FVector4
{
    float X, Y, Z, W;

    FVector4() : X(0), Y(0), Z(0), W(0) {}
    FVector4(float InX, float InY, float InZ, float InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
};

// ============================================================================
// 矩形类型
// ============================================================================
struct FVector2i
{
    int32 X, Y;

    FVector2i() : X(0), Y(0) {}
    FVector2i(int32 InX, int32 InY) : X(InX), Y(InY) {}
};

struct FIntPoint
{
    int32 X, Y;

    FIntPoint() : X(0), Y(0) {}
    FIntPoint(int32 InX, int32 InY) : X(InX), Y(InY) {}
};

struct FIntSize
{
    int32 Width, Height;

    FIntSize() : Width(0), Height(0) {}
    FIntSize(int32 InW, int32 InH) : Width(InW), Height(InH) {}
};

struct FRect
{
    float Left, Top, Right, Bottom;

    FRect() : Left(0), Top(0), Right(0), Bottom(0) {}
    FRect(float L, float T, float R, float B) : Left(L), Top(T), Right(R), Bottom(B) {}

    float GetWidth() const { return Right - Left; }
    float GetHeight() const { return Bottom - Top; }
    FVector2 GetSize() const { return FVector2(GetWidth(), GetHeight()); }
    FVector2 GetCenter() const { return FVector2((Left + Right) * 0.5f, (Top + Bottom) * 0.5f); }

    bool Contains(const FVector2& Point) const
    {
        return Point.X >= Left && Point.X <= Right && Point.Y >= Top && Point.Y <= Bottom;
    }
};

// ============================================================================
// 颜色类型
// ============================================================================
struct FLinearColor
{
    float R, G, B, A;

    FLinearColor() : R(1), G(1), B(1), A(1) {}
    FLinearColor(float InR, float InG, float InB, float InA = 1.0f)
        : R(InR), G(InG), B(InB), A(InA) {}

    static FLinearColor White() { return FLinearColor(1, 1, 1, 1); }
    static FLinearColor Black() { return FLinearColor(0, 0, 0, 1); }
    static FLinearColor Red() { return FLinearColor(1, 0, 0, 1); }
    static FLinearColor Green() { return FLinearColor(0, 1, 0, 1); }
    static FLinearColor Blue() { return FLinearColor(0, 0, 1, 1); }
    static FLinearColor Gray() { return FLinearColor(0.5f, 0.5f, 0.5f, 1); }
    static FLinearColor Cyan() { return FLinearColor(0, 1, 1, 1); }
    static FLinearColor Transparent() { return FLinearColor(0, 0, 0, 0); }

    FLinearColor operator*(float Scalar) const
    {
        return FLinearColor(R * Scalar, G * Scalar, B * Scalar, A);
    }

    FLinearColor operator+(const FLinearColor& C) const
    {
        return FLinearColor(R + C.R, G + C.G, B + C.B, A + C.A);
    }

    bool operator==(const FLinearColor& C) const
    {
        return R == C.R && G == C.G && B == C.B && A == C.A;
    }

    bool operator!=(const FLinearColor& C) const
    {
        return !(*this == C);
    }
};

struct FColor : public FLinearColor
{
    using FLinearColor::FLinearColor;

    // 从 0-255 RGBA 构造
    static FColor FromRGBA(uint8 R, uint8 G, uint8 B, uint8 A = 255)
    {
        return FColor(R / 255.0f, G / 255.0f, B / 255.0f, A / 255.0f);
    }
};

// ============================================================================
// 字符串类型
// ============================================================================
using FString = std::string;
using FWString = std::wstring;

// ============================================================================
// FName - 轻量级字符串标识符
// ============================================================================
class FName
{
public:
    FName() : m_Index(0) {}

    FName(const char* Str)
    {
        auto It = std::find(m_StringTable.begin(), m_StringTable.end(), std::string(Str));
        if (It == m_StringTable.end())
        {
            m_Index = static_cast<uint32>(m_StringTable.size());
            m_StringTable.push_back(std::string(Str));
        }
        else
        {
            m_Index = static_cast<uint32>(std::distance(m_StringTable.begin(), It));
        }
    }

    FName(const std::string& Str)
    {
        auto It = std::find(m_StringTable.begin(), m_StringTable.end(), Str);
        if (It == m_StringTable.end())
        {
            m_Index = static_cast<uint32>(m_StringTable.size());
            m_StringTable.push_back(Str);
        }
        else
        {
            m_Index = static_cast<uint32>(std::distance(m_StringTable.begin(), It));
        }
    }

    bool operator==(const FName& Other) const { return m_Index == Other.m_Index; }
    bool operator!=(const FName& Other) const { return m_Index != Other.m_Index; }
    bool operator<(const FName& Other) const { return m_Index < Other.m_Index; }

    uint32 GetIndex() const { return m_Index; }
    const std::string& ToString() const { return m_StringTable[m_Index]; }

private:
    uint32 m_Index;
    static std::vector<std::string> m_StringTable;
};

inline std::vector<std::string> FName::m_StringTable;

// ============================================================================
// 智能指针
// ============================================================================
template<typename T>
using TSharedPtr = std::shared_ptr<T>;

template<typename T>
using TUniquePtr = std::unique_ptr<T>;

template<typename T>
using TWeakPtr = std::weak_ptr<T>;

// ============================================================================
// 容器类型别名
// ============================================================================
template<typename T>
using TArray = std::vector<T>;

template<typename K, typename V>
using TMap = std::map<K, V>;

} // namespace ImWidgetV2
