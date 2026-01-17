# ============================================================================
# Git Auto Commit and Push Script
# Function: Auto add changes, create commit, create new branch and push to remote
# Author: AI Assistant
# Date: 2026-01-17
# ============================================================================

param(
    [string]$CommitMessage = "",
    [string]$BranchName = "",
    [switch]$Force = $false
)

$ErrorActionPreference = "Stop"

function Write-ColorOutput {
    param(
        [string]$Message,
        [string]$Color = "White"
    )
    Write-Host $Message -ForegroundColor $Color
}

function Show-Banner {
    Write-ColorOutput "`n========================================" "Cyan"
    Write-ColorOutput "  Git Auto Commit and Push Tool" "Cyan"
    Write-ColorOutput "========================================`n" "Cyan"
}

function Test-GitRepository {
    try {
        git rev-parse --git-dir 2>&1 | Out-Null
        return $true
    } catch {
        return $false
    }
}

function Main {
    Show-Banner
    
    if (-not (Test-GitRepository)) {
        Write-ColorOutput "ERROR: Not a git repository!" "Red"
        exit 1
    }
    
    Write-ColorOutput "[1/7] Checking git status..." "Yellow"
    $status = git status --porcelain
    
    if (-not $status) {
        Write-ColorOutput "No changes to commit." "Green"
        exit 0
    }
    
    Write-ColorOutput "Found changes:" "Cyan"
    git status --short
    Write-Host ""
    
    $currentBranch = git branch --show-current
    Write-ColorOutput "Current branch: $currentBranch" "Cyan"
    
    Write-ColorOutput "`n[2/7] Adding all changes to staging area..." "Yellow"
    git add -A
    Write-ColorOutput "Done!" "Green"
    
    if (-not $CommitMessage) {
        $timestamp = Get-Date -Format "yyyy-MM-dd HH:mm:ss"
        $CommitMessage = "Update code - $timestamp"
    }
    
    Write-ColorOutput "`n[3/7] Creating local commit..." "Yellow"
    Write-ColorOutput "Commit message: $CommitMessage" "Cyan"
    git commit -m $CommitMessage
    Write-ColorOutput "Done!" "Green"
    
    if (-not $BranchName) {
        $timestamp = Get-Date -Format "yyyyMMdd-HHmmss"
        $BranchName = "feature/update-$timestamp"
    }
    
    Write-ColorOutput "`n[4/7] Creating new branch: $BranchName" "Yellow"
    
    $branchExists = git branch --list $BranchName
    if ($branchExists) {
        Write-ColorOutput "WARNING: Branch $BranchName already exists!" "Red"
        $timestamp = Get-Date -Format "yyyyMMdd-HHmmss-fff"
        $BranchName = "feature/update-$timestamp"
        Write-ColorOutput "Using new branch name: $BranchName" "Yellow"
    }
    
    git checkout -b $BranchName
    Write-ColorOutput "Done!" "Green"
    
    Write-ColorOutput "`n[5/7] Pushing to remote repository..." "Yellow"
    
    try {
        if ($Force) {
            Write-ColorOutput "WARNING: Using force push!" "Red"
            git push -f origin $BranchName
        } else {
            git push -u origin $BranchName
        }
        Write-ColorOutput "Done!" "Green"
    } catch {
        Write-ColorOutput "ERROR: Push failed!" "Red"
        Write-ColorOutput "Error message: $_" "Red"
        
        Write-ColorOutput "`n[6/7] Rolling back..." "Yellow"
        git checkout $currentBranch
        git branch -D $BranchName
        Write-ColorOutput "Rolled back to original state." "Yellow"
        exit 1
    }
    
    Write-ColorOutput "`n[6/7] Checking remote branches..." "Yellow"
    git branch -r | Select-String $BranchName
    
    Write-ColorOutput "`n[7/7] Complete!" "Green"
    Write-ColorOutput "`n========================================" "Cyan"
    Write-ColorOutput "  Commit and push completed successfully!" "Green"
    Write-ColorOutput "========================================" "Cyan"
    Write-ColorOutput "`nBranch info:" "Cyan"
    Write-ColorOutput "  - Original branch: $currentBranch" "White"
    Write-ColorOutput "  - New branch: $BranchName" "White"
    Write-ColorOutput "  - Commit message: $CommitMessage" "White"
    Write-ColorOutput "`nTip: To switch back to original branch, run:" "Yellow"
    Write-ColorOutput "  git checkout $currentBranch`n" "White"
}

try {
    Main
} catch {
    Write-ColorOutput "`nError occurred: $_" "Red"
    exit 1
}
