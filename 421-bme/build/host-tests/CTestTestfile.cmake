# CMake generated Testfile for 
# Source directory: /home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests
# Build directory: /home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(bme280-stage-1-init "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-1-init")
set_tests_properties(bme280-stage-1-init PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-1-init-wrong-device "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-1-init-wrong-device")
set_tests_properties(bme280-stage-1-init-wrong-device PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-1-check-id "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-1-check-id")
set_tests_properties(bme280-stage-1-check-id PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-1-read-id "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-1-read-id")
set_tests_properties(bme280-stage-1-read-id PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-1-read-before-init "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-1-read-before-init")
set_tests_properties(bme280-stage-1-read-before-init PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-2-write-reg "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-2-write-reg")
set_tests_properties(bme280-stage-2-write-reg PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-2-raw-fresh "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-2-raw-fresh")
set_tests_properties(bme280-stage-2-raw-fresh PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-2-raw-io-error "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-2-raw-io-error")
set_tests_properties(bme280-stage-2-raw-io-error PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-2-raw-timeout-recovery "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-2-raw-timeout-recovery")
set_tests_properties(bme280-stage-2-raw-timeout-recovery PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-3-init-calibration "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-3-init-calibration")
set_tests_properties(bme280-stage-3-init-calibration PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-3-measure-compensation "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-3-measure-compensation")
set_tests_properties(bme280-stage-3-measure-compensation PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
add_test(bme280-stage-3-measure-io-error "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/build/host-tests/test-bme280" "stage-3-measure-io-error")
set_tests_properties(bme280-stage-3-measure-io-error PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;26;add_test;/home/amadeus/Рабочий стол/MFTI/es-student/421-bme/host-tests/CMakeLists.txt;0;")
subdirs("bme280-driver")
