include(${PROJECT_SOURCE_DIR}/cmake/godot-cpp.cmake)

set(VENDOR_MODULE_FILE
    ${CMAKE_CURRENT_BINARY_DIR}/gen/godot.cppm
)

# 使用clice将第三方库包装为模块库
# 注意clice的模块化是根据项目代码来决定宏的包装的(compile_commands.json)
# 所以如果库没有用到自己定义的宏,那么clice生成的宏包装不包含这个宏
add_custom_command(
    OUTPUT ${VENDOR_MODULE_FILE}
    COMMAND clice index --workspace "${PROJECT_SOURCE_DIR}"
    COMMAND clice modularize
        --partition "${PROJECT_SOURCE_DIR}/modules.json"
        --out "${CMAKE_CURRENT_BINARY_DIR}/gen"
    DEPENDS "${PROJECT_SOURCE_DIR}/modules.json"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    VERBATIM
)

