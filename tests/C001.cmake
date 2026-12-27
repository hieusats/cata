cmake_minimum_required(VERSION 3.21)

set(ENV{GIT_NO_REPLACE_OBJECTS} 1)
execute_process(COMMAND git rev-parse --verify HEAD^{commit}
    OUTPUT_VARIABLE revision OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)

function(private_directory result)
    execute_process(COMMAND mktemp -d .cata-tmp-XXXXXXXXXX
        OUTPUT_VARIABLE name OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
    set(${result} "${CMAKE_CURRENT_BINARY_DIR}/${name}" PARENT_SCOPE)
endfunction()

if(EXPORT)
    set(paths .gitignore LICENSE README.md SECURITY.md docs/CATA_MASTER_PLAN.md
        docs/RELEASE.md docs/contracts/C001.md tests/C001.cmake)
    execute_process(COMMAND git diff --cached --quiet --no-ext-diff --ignore-submodules=none
        "${revision}" -- RESULT_VARIABLE staged)
    if(NOT staged STREQUAL "0")
        message(FATAL_ERROR "Cannot export: index differs from HEAD or Git failed")
    endif()
    if(EXISTS cata-source.tar OR IS_SYMLINK cata-source.tar)
        message(FATAL_ERROR "Refusing to replace cata-source.tar")
    endif()

    private_directory(stage)
    file(MAKE_DIRECTORY "${stage}/docs/contracts" "${stage}/tests")
    foreach(path IN LISTS paths)
        execute_process(COMMAND git ls-tree "${revision}" -- "${path}"
            OUTPUT_VARIABLE entry COMMAND_ERROR_IS_FATAL ANY)
        if(NOT entry MATCHES "^100(644|755) blob ")
            message(FATAL_ERROR "Expected a committed regular file at ${path}")
        endif()
        execute_process(COMMAND git cat-file blob "${revision}:${path}"
            OUTPUT_FILE "${stage}/${path}" COMMAND_ERROR_IS_FATAL ANY)
    endforeach()
    execute_process(COMMAND "${CMAKE_COMMAND}" -E tar cf source.tar --format=gnutar ${paths}
        WORKING_DIRECTORY "${stage}" COMMAND_ERROR_IS_FATAL ANY)
    file(CHMOD "${stage}/source.tar" PERMISSIONS OWNER_READ OWNER_WRITE)
    execute_process(COMMAND ln -T "${stage}/source.tar" cata-source.tar
        COMMAND_ERROR_IS_FATAL ANY)
    file(REMOVE_RECURSE "${stage}")
    message(STATUS "Archived ${revision} in cata-source.tar")
    return()
endif()

foreach(key IN ITEMS GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE GIT_COMMON_DIR)
    unset(ENV{${key}})
endforeach()
private_directory(temp)
set(repo "${temp}/checkout")
execute_process(COMMAND git clone --quiet --shared --no-checkout . "${repo}"
    COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND git read-tree "${revision}" WORKING_DIRECTORY "${repo}"
    COMMAND_ERROR_IS_FATAL ANY)
set(archive "${repo}/cata-source.tar")
foreach(private_file IN ITEMS weights/dummy.gguf profiles/private.json)
    file(WRITE "${repo}/${private_file}" "synthetic")
    execute_process(COMMAND git add -f -- "${private_file}" WORKING_DIRECTORY "${repo}"
        COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${CMAKE_COMMAND}" -DEXPORT=ON -P "${CMAKE_CURRENT_LIST_FILE}"
        WORKING_DIRECTORY "${repo}" RESULT_VARIABLE status ERROR_VARIABLE error)
    if(status STREQUAL "0" OR EXISTS "${archive}" OR NOT error MATCHES "index differs")
        message(FATAL_ERROR "Expected refusal for ${private_file}: ${error}")
    endif()
    execute_process(COMMAND git read-tree "${revision}" WORKING_DIRECTORY "${repo}"
        COMMAND_ERROR_IS_FATAL ANY)
endforeach()

file(WRITE "${repo}/README.md" "local change")
execute_process(COMMAND "${CMAKE_COMMAND}" -DEXPORT=ON -P "${CMAKE_CURRENT_LIST_FILE}"
    WORKING_DIRECTORY "${repo}" COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_COMMAND}" -E tar tf "${archive}"
    OUTPUT_VARIABLE listing COMMAND_ERROR_IS_FATAL ANY)
set(expected [=[.gitignore
LICENSE
README.md
SECURITY.md
docs/CATA_MASTER_PLAN.md
docs/RELEASE.md
docs/contracts/C001.md
tests/C001.cmake
]=])
if(NOT listing STREQUAL expected)
    message(FATAL_ERROR "Unexpected archive members: ${listing}")
endif()
file(ARCHIVE_EXTRACT INPUT "${archive}" DESTINATION "${temp}/unpacked")
execute_process(COMMAND git rev-parse "${revision}:README.md"
    OUTPUT_VARIABLE committed COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND git hash-object --no-filters "${temp}/unpacked/README.md"
    OUTPUT_VARIABLE archived COMMAND_ERROR_IS_FATAL ANY)
if(NOT archived STREQUAL committed)
    message(FATAL_ERROR "Archive does not contain the committed README.md")
endif()
file(REMOVE_RECURSE "${temp}")
message(STATUS "C001 passed")
