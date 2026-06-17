function Find-QtKit {
    param(
        [string]$QtRoot = "C:\Qt"
    )

    if (-not (Test-Path $QtRoot)) {
        return $null
    }

    $kits = @()
    Get-ChildItem $QtRoot -Directory -ErrorAction SilentlyContinue | ForEach-Object {
        Get-ChildItem $_.FullName -Directory -ErrorAction SilentlyContinue | Where-Object {
            $_.Name -in @('msvc2022_64', 'mingw_64')
        } | ForEach-Object {
            $kits += $_
        }
    }

    if ($kits.Count -eq 0) {
        return $null
    }

    $preferred = $kits | Where-Object { $_.Name -eq 'msvc2022_64' } | Select-Object -First 1
    if ($preferred) {
        return $preferred.FullName
    }

    return ($kits | Where-Object { $_.Name -eq 'mingw_64' } | Select-Object -First 1).FullName
}

function Find-MingwRoot {
    param(
        [string]$QtRoot = "C:\Qt"
    )

    $candidate = Join-Path $QtRoot "Tools\mingw1310_64"
    if (Test-Path $candidate) {
        return $candidate
    }

    return $null
}

