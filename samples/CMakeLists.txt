function(noengine_add_sample name)
    add_executable(sample_${name} ${name}/main.cpp)
    target_link_libraries(sample_${name} PRIVATE NoEngine::NoEngine)
    noengine_set_warnings(sample_${name})
endfunction()

noengine_add_sample(01_window)