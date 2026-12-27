cmake_minimum_required(VERSION 3.21)

set(script "${CMAKE_CURRENT_LIST_DIR}/../cmake/Notices.cmake")
set(excerpt [=[
MAX_HEADER_BYTES = 64 * 1024 * 1024
MAX_METADATA_KEYS = 4096
MAX_STRING_BYTES = 1024 * 1024
]=])

function(apache_fixture dir)
    file(WRITE "${dir}/palette.txt" "# Modified by Cata: added blue.\nred\nblue\n")
    file(WRITE "${dir}/NOTICE" "Synthetic palette fixture. Copyright 2026 Example Vendor.\n")
    file(WRITE "${dir}/CHANGES" "Cata modified palette.txt by adding blue.\n")
    file(WRITE "${dir}/LICENSE" [=[

                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

   TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

   1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

   2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

   3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

   4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

   5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

   6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

   7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

   8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

   9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

   END OF TERMS AND CONDITIONS

   APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

   Copyright [yyyy] [name of copyright owner]

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.
]=])
endfunction()

if(APACHE_FIXTURE)
    execute_process(COMMAND mkdir -m 700 apache COMMAND_ERROR_IS_FATAL ANY)
    apache_fixture(apache)
    return()
endif()

function(reject dir component reason)
    execute_process(COMMAND "${CMAKE_COMMAND}" "-DCOMPONENT=${component}" -P "${script}"
        WORKING_DIRECTORY "${dir}" RESULT_VARIABLE status ERROR_VARIABLE error)
    if(status STREQUAL "0" OR NOT error MATCHES "${reason}" OR EXISTS "${dir}/component.tar")
        message(FATAL_ERROR "Expected refusal for ${reason}: ${error}")
    endif()
endfunction()

function(stage dir component expected)
    execute_process(COMMAND "${CMAKE_COMMAND}" "-DCOMPONENT=${component}" -P "${script}"
        WORKING_DIRECTORY "${dir}" COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E tar tf "${dir}/component.tar"
        OUTPUT_VARIABLE members COMMAND_ERROR_IS_FATAL ANY)
    if(NOT members STREQUAL expected)
        message(FATAL_ERROR "Unexpected archive members: ${members}")
    endif()
    file(ARCHIVE_EXTRACT INPUT "${dir}/component.tar" DESTINATION "${dir}/unpacked")
    file(READ "${dir}/unpacked/component.json" record)
    foreach(field IN ITEMS origin revision spdx distribution conditions)
        string(JSON value GET "${record}" "${field}")
        if(NOT value)
            message(FATAL_ERROR "Missing ${field} in ${component}")
        endif()
    endforeach()
    set(metadata "${record}" PARENT_SCOPE)
endfunction()

execute_process(COMMAND mktemp -d .cata-tmp-XXXXXXXXXX
    OUTPUT_VARIABLE tmp OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
set(root "${CMAKE_CURRENT_BINARY_DIR}/${tmp}")
set(strata "${root}/strata")
file(WRITE "${strata}/excerpt.txt" "${excerpt}")
file(WRITE "${strata}/private.txt" "not reviewed")
file(WRITE "${strata}/Strata-MIT.txt" "not the upstream notice")
stage("${strata}" strata "component.json\nexcerpt.txt\nStrata-MIT.txt\n")
file(SHA256 "${strata}/unpacked/Strata-MIT.txt" notice)
file(READ "${strata}/unpacked/excerpt.txt" archived)
string(JSON pin GET "${metadata}" revision)
string(JSON license GET "${metadata}" spdx)
set(expected_notice 949b9b0aada7476006469e58ee4ffb0e0f68c2d9137e90a356757b61a09d37f0)
if(WRONG_EXPECTATION)
    set(expected_notice "deliberately wrong")
endif()
if(NOT notice STREQUAL expected_notice)
    message(FATAL_ERROR "Unexpected archived MIT notice digest: ${notice}")
endif()
if(NOT archived STREQUAL excerpt OR NOT license STREQUAL "MIT" OR
        NOT pin STREQUAL "464a7bde8c67caf98a65a971fa8bc9856720941c")
    message(FATAL_ERROR "Incorrect Strata excerpt or provenance")
endif()

file(SHA256 "${strata}/component.tar" original)
execute_process(COMMAND "${CMAKE_COMMAND}" -DCOMPONENT=restricted -P "${script}"
    WORKING_DIRECTORY "${strata}" RESULT_VARIABLE status ERROR_VARIABLE error)
file(SHA256 "${strata}/component.tar" after)
if(status STREQUAL "0" OR NOT after STREQUAL original OR NOT error MATCHES "Refusing to replace")
    message(FATAL_ERROR "Existing archive not protected: ${error}")
endif()

set(vendor "${root}/vendor café")
apache_fixture("${vendor}")
foreach(name IN ITEMS LICENSE CHANGES NOTICE)
    file(RENAME "${vendor}/${name}" "${vendor}/omitted")
    reject("${vendor}" apache "Required regular file: ${name}")
    file(RENAME "${vendor}/omitted" "${vendor}/${name}")
endforeach()
file(APPEND "${vendor}/LICENSE" "unreviewed")
reject("${vendor}" apache "Unreviewed bytes: LICENSE")
apache_fixture("${vendor}")
file(APPEND "${vendor}/CHANGES" "unreviewed")
reject("${vendor}" apache "Unreviewed bytes: CHANGES")

set(pack "${root}/pack")
file(WRITE "${pack}/restricted.gguf" "private fixture content")
stage("${pack}" restricted "component.json\n")
string(JSON distribution GET "${metadata}" distribution)
if(NOT distribution STREQUAL "metadata-only" OR metadata MATCHES "private fixture content")
    message(FATAL_ERROR "Restricted pack leaked or mislabeled")
endif()

apache_fixture("${vendor}")
stage("${vendor}" apache "component.json\nLICENSE\nNOTICE\nCHANGES\npalette.txt\n")
foreach(name IN ITEMS LICENSE NOTICE CHANGES palette.txt)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files
        "${vendor}/${name}" "${vendor}/unpacked/${name}" COMMAND_ERROR_IS_FATAL ANY)
endforeach()

set(bad "${root}/unreviewed")
file(WRITE "${bad}/excerpt.txt" "${excerpt}extra payload\n")
reject("${bad}" strata "Unreviewed bytes: excerpt.txt")
reject("${bad}" unknown "Choose a reviewed COMPONENT")
file(REMOVE "${bad}/excerpt.txt")
file(CREATE_LINK "${strata}/excerpt.txt" "${bad}/excerpt.txt" SYMBOLIC)
reject("${bad}" strata "Required regular file: excerpt.txt")
file(REMOVE_RECURSE "${root}")
message(STATUS "C002 passed")
