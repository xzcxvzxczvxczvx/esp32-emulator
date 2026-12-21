1. how to download sdl3, vs c++, vcpckg

2. how to path config sdl3, vs c++, vcpckg

- plug cover debugging steps and sysdm.cpl for pws commands

maybe we can create a manual script (by hand) and a .ps1 script

3. 



js command lists that r organized 



1. Base dependencies
winget install --id Microsoft.VisualStudio.2022.Community -e
winget install --id Kitware.CMake -e
winget install --id Git.Git -e


alternative,
- install Visual Studio Community manually from the Microsoft website (select “Desktop development with C++”)

- install CMake from cmake.org (Windows installer)

- install Git from git-scm.com

2. vcpckg installation

(open powershell)
type these commands in step by step
1. cd C:\
2. git clone https://github.com/microsoft/vcpkg.git 
3. cd C:\vcpkg
4. .\bootstrap-vcpkg.bat
5. C:\vcpkg\vcpkg.exe install paho-mqtt paho-mqttpp3 --triplet x64-windows

alternatively you can add the vcpkg folder to path via win + r, search up
sysdm.cpl, and find environment variables, then click on user path 
and add C:\vcpkg, from there you can create a new powershell and
run vcpkg [command] instead of referencing the path in your terminal

