## Ubuntu
sudo apt update
sudo apt install build-essential cmake qt6-base-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/inventaris

## Windows
Pasang Qt 6 melalui Qt Online Installer. Pilih kit yang sesuai, misalnya MSVC 2022 64-bit.
Pasang Visual Studio 2022 dengan workload Desktop development with C++, serta CMake.
Buka Developer PowerShell, masuk ke folder proyek, lalu jalankan perintah berikut. Ganti contoh path Qt dengan lokasi instalasi Qt Anda:

cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64"

cmake --build build --config Release $env:PATH = "C:\Qt\6.x.x\msvc2022_64\bin;$env:PATH"
.\build\Release\inventaris.exe
