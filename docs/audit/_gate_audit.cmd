@echo off
cd /d H:\Desktop\ArtPlus
set OUT=docs\audit\_gate_audit.log
echo === STAGE AUDIT F-010 === > "%OUT%"
python scripts\gate.py --feature F-010 --stage audit >> "%OUT%" 2>&1
echo EXITCODE_AUDIT=%ERRORLEVEL% >> "%OUT%"
echo === EMIT TOKEN AGAIN === >> "%OUT%"
python scripts\gate.py --feature F-010 --emit-token >> "%OUT%" 2>&1
echo EXITCODE_TOKEN=%ERRORLEVEL% >> "%OUT%"
echo === END === >> "%OUT%"
