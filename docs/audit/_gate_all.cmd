@echo off
cd /d H:\Desktop\ArtPlus
set OUT=docs\audit\_gate_all.log
echo === GATE ALL === > "%OUT%"
python scripts\gate.py --all >> "%OUT%" 2>&1
echo EXITCODE_ALL=%ERRORLEVEL% >> "%OUT%"
echo === EMIT TOKEN F-010 === >> "%OUT%"
python scripts\gate.py --feature F-010 --emit-token >> "%OUT%" 2>&1
echo EXITCODE_TOKEN=%ERRORLEVEL% >> "%OUT%"
echo === END === >> "%OUT%"
