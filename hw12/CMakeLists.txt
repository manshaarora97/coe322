cmake_minimum_required( VERSION 3.20 )
project( EigenHomework
  DESCRIPTION "Eigen homework: Jacobi method and system solving"
  VERSION 1.0 )

find_package( Eigen3 REQUIRED )

# Exercise 2: Jacobi method
add_executable( jacobi )
target_sources( jacobi PRIVATE
  jacobi.cpp
)
target_compile_features( jacobi PRIVATE cxx_std_23 )
target_link_libraries( jacobi PUBLIC Eigen3::Eigen )

# Exercise 3: system solving
add_executable( solve )
target_sources( solve PRIVATE
  solve.cpp
)
target_compile_features( solve PRIVATE cxx_std_23 )
target_link_libraries( solve PUBLIC Eigen3::Eigen )

install( TARGETS jacobi solve DESTINATION . )
