function Import-VsDevShell {
	# check if cl.exe is found
	$ClExists = [boolean](Get-Command cl.exe -ErrorAction SilentlyContinue)
	if ($ClExists) {
		return
	}

	$VsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
	$VsInstallPath = & $VsWhere -property resolvedInstallationPath
	$DevShellPath = Join-Path $VsInstallPath 'Common7\Tools\Microsoft.VisualStudio.DevShell.dll'

	Import-Module $DevShellPath

	Push-Location
	Enter-VsDevShell -VsInstallPath $VsInstallPath
	Pop-Location
}

function Activate-PythonEnv {
	$ActivatePath = Join-Path $PSScriptRoot ".venv\Scripts\Activate.ps1"
	&$ActivatePath
}

Import-VsDevShell
Activate-PythonEnv

cmake -B build -DCMAKE_BUILD_TYPE=Debug `
	-G "Ninja" `
	&& cmake --build build
exit $LASTEXITCODE