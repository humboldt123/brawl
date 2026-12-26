#pragma once

// One shared instance of T, created at its first use.
template <typename T>
class soSingletonHolder {
public:
    static T* getInstance() {
        static T instance;
        return &instance;
    }
};
