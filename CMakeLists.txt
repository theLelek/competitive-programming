cmake_minimum_required(VERSION 4.0)
project(competetive_programming)

set(CMAKE_CXX_STANDARD 14)

add_executable(competetive_programming
        usaco/course_schedule.cpp
        cses/graph/course_schedule.cpp
        cses/graph/course_schedule.cpp
        cses/graph/course_schedule.cpp
        cses/graph/course_schedule_kahns_algorithm.cpp
        cses/graph/round_trip_2.cpp
        cses/tree_algorithms/subordinates.cpp
        cses/tree_algorithms/tree_distances_1.cpp
        cses/range_queries/dynamic_range_sum_queries_2.cpp
        spoj/horrible_queries.cpp
        cses/range_queries/range_updates_and_sums.cpp
)
