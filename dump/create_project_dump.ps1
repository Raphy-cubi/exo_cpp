param(
    [string]$OutputPath = (Join-Path $PSScriptRoot "project_dump.txt")
)

$ErrorActionPreference = "Stop"

$ProjectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$Utf8NoBom = New-Object System.Text.UTF8Encoding($false)

$IncludedExtensions = @(
    ".c", ".cc", ".cpp", ".cxx",
    ".h", ".hh", ".hpp", ".hxx",
    ".md", ".txt",
    ".json", ".html", ".css",
    ".js", ".jsx", ".ts", ".tsx",
    ".py", ".ps1",
    ".yml", ".yaml", ".toml", ".ini", ".cmake",
    ".gitignore"
)

$ExcludedDirectories = @(
    ".git",
    "dump",
    "build",
    "cmake-build-debug",
    "cmake-build-release",
    "node_modules",
    ".vs",
    "bin",
    "obj",
    "Debug",
    "Release",
    "x64"
)

function Get-RelativePath {
    param([string]$Path)

    $relative = $Path.Substring($ProjectRoot.Length).TrimStart("\", "/")
    return $relative.Replace("\", "/")
}

function Test-IsExcluded {
    param([string]$Path)

    $relative = Get-RelativePath $Path
    $parts = $relative -split "[\\/]"

    foreach ($part in $parts) {
        if ($ExcludedDirectories -contains $part) {
            return $true
        }
    }

    return $false
}

function Write-Section {
    param(
        [System.IO.StreamWriter]$Writer,
        [string]$Title
    )

    $Writer.WriteLine("")
    $Writer.WriteLine("================================================================================")
    $Writer.WriteLine($Title)
    $Writer.WriteLine("================================================================================")
}

$allFiles = Get-ChildItem -Path $ProjectRoot -Recurse -File -Force |
    Where-Object {
        -not (Test-IsExcluded $_.FullName) -and
        ($IncludedExtensions -contains $_.Extension.ToLowerInvariant())
    } |
    Sort-Object FullName

$writer = New-Object System.IO.StreamWriter($OutputPath, $false, $Utf8NoBom)

try {
    $writer.WriteLine("Project dump")
    $writer.WriteLine("Generated at: {0}" -f (Get-Date -Format "yyyy-MM-dd HH:mm:ss K"))
    $writer.WriteLine("Project root: {0}" -f $ProjectRoot)
    $writer.WriteLine("Included extensions: {0}" -f ($IncludedExtensions -join ", "))
    $writer.WriteLine("Excluded directories: {0}" -f ($ExcludedDirectories -join ", "))

    Write-Section $writer "Git status"
    try {
        $gitStatus = git -C $ProjectRoot status --short 2>&1
        if ($gitStatus) {
            foreach ($line in $gitStatus) {
                $writer.WriteLine($line)
            }
        }
        else {
            $writer.WriteLine("Clean working tree or no short status output.")
        }
    }
    catch {
        $writer.WriteLine("Git status unavailable: {0}" -f $_.Exception.Message)
    }

    Write-Section $writer "Included file list"
    foreach ($file in $allFiles) {
        $writer.WriteLine((Get-RelativePath $file.FullName))
    }

    Write-Section $writer "File contents"
    foreach ($file in $allFiles) {
        $relative = Get-RelativePath $file.FullName
        $writer.WriteLine("")
        $writer.WriteLine("--------------------------------------------------------------------------------")
        $writer.WriteLine("FILE: {0}" -f $relative)
        $writer.WriteLine("--------------------------------------------------------------------------------")

        try {
            $content = Get-Content -Path $file.FullName -Raw -Encoding UTF8
            $writer.WriteLine($content)
        }
        catch {
            $writer.WriteLine("[Could not read file as UTF-8 text: {0}]" -f $_.Exception.Message)
        }
    }
}
finally {
    $writer.Dispose()
}

Write-Host ("Dump written to {0}" -f $OutputPath)
