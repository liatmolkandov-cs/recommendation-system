cmake_minimum_required(VERSION 4.0)
project(ex5)

set(CMAKE_CXX_STANDARD 20)

add_executable(ex5
        Movie.cpp
        Movie.h
        RecommendationSystem.cpp
        RecommendationSystem.h
        RecommendationSystemLoader.cpp
        RecommendationSystemLoader.h
        User.cpp
        User.h
        UsersLoader.cpp
        UsersLoader.h

)
