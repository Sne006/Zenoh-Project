@echo off
echo ============================================
echo   Zenoh Latency Test - Build and Run Guide
echo ============================================

echo.
echo STEP 1 - Cloning zenoh-c...
git clone https://github.com/eclipse-zenoh/zenoh-c.git
cd zenoh-c
echo.

echo STEP 2 - Building zenoh-c...
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DZENOHC_BUILD_WITH_SHARED_LIBS=OFF
cmake --build . --config Release
cmake --install . --prefix C:/zenoh-c-install
cd ../..
echo zenoh-c built and installed to C:/zenoh-c-install
echo.

echo STEP 3 - Cloning zenoh-pico...
git clone https://github.com/eclipse-zenoh/zenoh-pico.git
cd zenoh-pico
echo.

echo STEP 4 - Building zenoh-pico...
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DWITH_ZENOH_PICO_TRANSPORT_UNICAST=ON
cmake --build . --config Release
cmake --install . --prefix C:/zenoh-pico-install
cd ../..
echo zenoh-pico built and installed to C:/zenoh-pico-install
echo.

echo STEP 5 - Building test programs...
mkdir build_tests
cd build_tests
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -Dzenohc_DIR=C:/zenoh-c-install/lib/cmake/zenohc -Dzenohpico_DIR=C:/zenoh-pico-install/lib/cmake/zenohpico
cmake --build . --config Release
cd ..
echo.
echo Build complete! Executables are in build_tests/
echo.
echo ============================================
echo   HOW TO RUN EACH TEST
echo ============================================
echo.
echo --- TEST 1: Broker Mode ---
echo Terminal 1: start zenohd.exe (router must be running)
echo Terminal 2: build_tests\sub_broker.exe
echo Terminal 3: build_tests\pub_broker.exe
echo.
echo --- TEST 2: Peer to Peer Mode ---
echo Terminal 1: build_tests\sub_peer.exe
echo Terminal 2: build_tests\pub_peer.exe
echo (No router needed)
echo.
echo --- TEST 3: Multicast Mode ---
echo Terminal 1: build_tests\sub_multicast.exe
echo Terminal 2: build_tests\pub_multicast.exe
echo (No router needed - uses UDP multicast)
echo.
echo --- TEST 4: Zenoh-Pico Mode ---
echo Terminal 1: start zenohd.exe (router must be running)
echo Terminal 2: build_tests\sub_pico.exe
echo Terminal 3: build_tests\pub_pico.exe
echo.
pause
