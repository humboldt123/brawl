#pragma once

// The holder of a shared instance. Its name comes from the map's getInstance copies; the member's name is a hypothesis.
// The null objects of the array templates (so_null.cpp) and of the fighters' observer lists (ft_null.cpp) live here.
template <class T>
class soSingletonConcrete {
public:
    static T* getInstance();
    static T ms_instance;
};
