@echo off
echo Starting The Communication System...
start cmd /k receiver.exe
timeout /t 1
start cmd /k server.exe
timeout /t 1
start cmd /k sender.exe
echo System Running in external windows!
exit