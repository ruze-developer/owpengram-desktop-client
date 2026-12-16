$ErrorActionPreference = 'Stop'
$setup = (Resolve-Path .\out\eblaGram-Setup-x64.exe).Path
$target = Join-Path $env:RUNNER_TEMP 'eblaGram smoke test'
$lnk = Join-Path ([Environment]::GetFolderPath('DesktopDirectory')) 'eblaGram.lnk'
$config = Join-Path $target 'tdata\exd.json'
function Invoke-Setup([string]$tasks) {
    $result = Start-Process $setup -Wait -PassThru -ArgumentList "/VERYSILENT /SUPPRESSMSGBOXES /NORESTART /LANG=ru /DIR=`"$target`" /TASKS=`"$tasks`""
    if ($result.ExitCode -ne 0) { throw "Setup failed $($result.ExitCode)" }
    foreach ($file in 'eblaGram.exe','python\python311.dll','python\tgws\exd_tgws.py') {
        if ((Get-FileHash "$target\$file").Hash -ne (Get-FileHash "dist\$file").Hash) { throw $file }
    }
}
Invoke-Setup '!ayu,!desktopicon'
if ((Test-Path $config) -or (Test-Path $lnk)) { throw 'Unexpected opt-in' }
Invoke-Setup 'ayu,desktopicon'
$settings = Get-Content -Raw $config | ConvertFrom-Json
foreach ($key in 'ayu_features','ayu_keep_deleted','ayu_edit_history','ghost_read','ghost_online','ghost_typing','ghost_stories','ghost_offline') {
    if ($settings.$key -ne $true) { throw "Missing $key" }
}
$link = (New-Object -ComObject WScript.Shell).CreateShortcut($lnk)
if ($link.TargetPath -ne "$target\eblaGram.exe") { throw 'Wrong shortcut' }
'{"ayu_features":false,"existing":42}' | Set-Content $config
$before = (Get-FileHash $config).Hash
Invoke-Setup 'ayu,desktopicon'
if ((Get-FileHash $config).Hash -ne $before) { throw 'Settings overwritten' }
$p = Start-Process "$target\unins000.exe" -Wait -PassThru -ArgumentList '/VERYSILENT /NORESTART /SUPPRESSMSGBOXES'
if ($p.ExitCode -or (Test-Path $lnk) -or (Test-Path "$target\eblaGram.exe") -or ((Get-FileHash $config).Hash -ne $before)) { throw 'Uninstall failed' }
