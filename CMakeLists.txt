cmake_minimum_required(VERSION 3.20)
project(MyProjectSql1)
add_executable(MyProjectSql1 Source.cpp)
set(PostgreSQL_ROOT "C:/Program Files/PostgreSQL/18")
add_subdirectory(C:/libs/libpqxx-7.10 libpqxx-build)

target_compile_features(MyProjectSql1 PRIVATE cxx_std_20)
target_link_libraries(MyProjectSql1 pqxx)