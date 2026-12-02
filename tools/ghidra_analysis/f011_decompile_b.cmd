@echo off
set JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-25.0.5.8-hotspot
call "H:\Desktop\ArtPlus\tools\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "H:\Desktop\ArtPlus\tools\ghidra_projects" "F011_DAE" -process "DocumentAutomationEngine.dll" -noanalysis -scriptPath "H:\Desktop\ArtPlus\tools\ghidra_analysis" -postScript "DecompileF011b.java"
exit /b %ERRORLEVEL%
