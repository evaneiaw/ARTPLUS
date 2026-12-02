@echo off
chcp 65001 >nul
cd /d H:\Desktop\ArtPlus
git status --short > "H:\Desktop\ArtPlus\docs\audit\_git.txt" 2>&1
echo EXIT=%ERRORLEVEL%>> "H:\Desktop\ArtPlus\docs\audit\_git.txt"
