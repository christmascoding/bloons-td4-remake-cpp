param(
    [string]$Root = "C:\Users\jonas\Documents\DHBW\Vorlesungen\SWEng2\SW_Engineering_II",
    [string]$AssetsDir = "assets",
    [switch]$DryRun
)

$ErrorActionPreference = "Stop"

$sourceSprites = Join-Path $Root "bloons_td4_assets\sprites"
$symbolsCsv = Join-Path $Root "bloons_td4_assets\export_all_assets\symbolClass\symbols.csv"
$destRoot = Join-Path $Root $AssetsDir

if (-not (Test-Path $sourceSprites)) { throw "Source sprites folder not found: $sourceSprites" }
if (-not (Test-Path $symbolsCsv)) { throw "symbols.csv not found: $symbolsCsv" }

# Load symbol map
$symbolMap = @{}
Get-Content $symbolsCsv | ForEach-Object {
    if ($_ -match '^(\d+);"(.+)"$') {
        $symbolMap[$Matches[1]] = $Matches[2]
    }
}

function Sanitize-Name([string]$name) {
    if (-not $name) { return "Unknown" }
    $clean = $name -replace '\.', '_' -replace '[<>:"/\\|?*]', '_' -replace '\s+', '_' 
    $clean = $clean.Trim('_')
    if ($clean.Length -eq 0) { return "Unknown" }
    return $clean
}

function Get-Category([string]$name) {
    $n = $name.ToLowerInvariant()

    if ($n -match '^trackpiece|^tracknode|^trackeditor|trackpreview|entrypoint|exitpoint|pathhit|waterhit') { return "Maps" }
    if ($n -match '^bloon_|^balloon$') { return "Bloons" }
    if ($n -match 'towergfx|tower|monkey|bananafarm|spikefactory|spikeopult|dartlinggun|cannontower|mortartower|gluemonkey|boomerangmonkey|dartmonkey|supermonkey|icetower|tacktower|ship$|monkeyace|monkeywizard|monkeybeacon|catapulttower|planeinner|mortarbarrel') { return "Towers" }
    if ($n -match 'dart$|superdart|boomerang$|bomb$|glaive|giantdart|frag$|laser$|magicmissile|missile$|moabmissile|grape$|fireball$|plasma$|sunbeam|spikeyball|spikeyballs|roadspikes|factoryspikes|pineapple|tack$|bullet$|lightsabre|glue$|gluesplat|gluesplatter|icebomb|mortarhit') { return "Projectiles" }
    if ($n -match 'freeze|glue\d+|splat|pop\d+|explosion|tempest|tornado|blades|light_|ls_innerinner|spikeyballanim|moneygain|eyes|miss$|reload') { return "Effects" }
    if ($n -match 'btn_|menu_|mainmenu|panel|win|lose|alert|choose|toweroptions|towerinfo|attackradius|towerplace|roundinfo|suggestions|soundtoggle|mute|backing|gouprank|medalz|track\d+btn|error_dialog|createaccount|saving|playarea|intro|sandboxui|buy|sell|collect_') { return "UI" }

    return "Misc"
}

if (-not (Test-Path $destRoot)) {
    if (-not $DryRun) { New-Item -ItemType Directory -Path $destRoot | Out-Null }
}

$manifest = @()
Get-ChildItem -Directory $sourceSprites | ForEach-Object {
    $dir = $_
    $id = $null
    $namePart = $null

    if ($dir.Name -match '^DefineSprite_(\d+)(?:_(.+))?$') {
        $id = $Matches[1]
        $namePart = $Matches[2]
    }

    $mappedName = $null
    if ($id -and $symbolMap.ContainsKey($id)) { $mappedName = $symbolMap[$id] }

    $resolvedName = if ($mappedName) { $mappedName } elseif ($namePart) { $namePart } else { $dir.Name }
    $category = Get-Category $resolvedName
    $sanitized = Sanitize-Name $resolvedName

    $destCategory = Join-Path $destRoot $category
    $destPath = Join-Path $destCategory $sanitized

    if (Test-Path $destPath) {
        $destPath = Join-Path $destCategory ("{0}__{1}" -f $sanitized, $id)
    }

    if (-not $DryRun) {
        if (-not (Test-Path $destCategory)) { New-Item -ItemType Directory -Path $destCategory | Out-Null }
        Copy-Item -Recurse -Force -Path $dir.FullName -Destination $destPath
    }

    $manifest += [PSCustomObject]@{
        Symbol = $id
        Name = $resolvedName
        Category = $category
        Source = $dir.FullName
        Destination = $destPath
    }
}

$manifestPath = Join-Path $destRoot "asset_manifest.csv"
$manifest | Export-Csv -NoTypeInformation $manifestPath
Write-Output "Wrote manifest to $manifestPath"