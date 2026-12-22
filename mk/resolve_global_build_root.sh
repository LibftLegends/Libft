#!/usr/bin/env sh

set -eu

requested_root=${1:?}
alias_directory=${2:?}
mkdir -p -- "$requested_root" "$alias_directory"
physical_root=$(CDPATH= cd -- "$requested_root" && pwd -P)
root_key=$(printf '%s\n' "$physical_root" | cksum | awk '{print $1 "_" $2}')
root_alias="$alias_directory/$root_key"

if [ ! -e "$root_alias" ] && [ ! -L "$root_alias" ]; then
    case $(uname -s) in
        MINGW*|MSYS*|CYGWIN*)
            LIBFT_ROOT_ALIAS=$(cygpath -aw "$root_alias")
            LIBFT_ROOT_TARGET=$(cygpath -aw "$physical_root")
            export LIBFT_ROOT_ALIAS LIBFT_ROOT_TARGET
            powershell.exe -NoProfile -NonInteractive -Command '
                $ErrorActionPreference = "Stop"
                New-Item -ItemType Junction -Path $env:LIBFT_ROOT_ALIAS -Target $env:LIBFT_ROOT_TARGET | Out-Null
            ' >/dev/null 2>&1 || true
            ;;
        Darwin|*BSD)
            ln -sh -- "$physical_root" "$root_alias" 2>/dev/null || true
            ;;
        *)
            ln -sT -- "$physical_root" "$root_alias" 2>/dev/null || true
            ;;
    esac
fi

# Accept a concurrently created alias only if it resolves to the same root.
if [ ! "$root_alias" -ef "$physical_root" ]; then
    printf 'Unable to link %s to %s\n' "$root_alias" "$physical_root" >&2
    exit 1
fi

printf '%s\n' "$root_alias"
