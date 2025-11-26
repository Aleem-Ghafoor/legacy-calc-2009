@echo off
echo Generating Doxygen Documentation...
doxygen Doxyfile
if %errorlevel% == 0 (
    echo ✅ Documentation generated successfully!
    echo Opening documentation...
    start docs\html\index.html
) else (
    echo ❌ Documentation generation failed!
)
pause