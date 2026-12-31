#!/usr/bin/env sh

set -eu

response_file=$1
object_root=$2
source_root=$3
shift 3

mkdir -p "$(dirname "$response_file")"
: > "$response_file"

object_directories=
while [ "$#" -gt 0 ]
do
    if [ "$1" = "--" ]; then
        shift
        break
    fi
    object_directories="$object_directories $1"
    shift
done
excluded_objects=$*

append_objects()
{
    if [ ! -d "$1" ]; then
        return 0
    fi
    for object_file in "$1"/*.o
    do
        if [ ! -f "$object_file" ]; then
            continue
        fi
        relative_object=${object_file#"$object_root"/}
        source_file="$source_root/${relative_object%.o}.cpp"
        excluded=0
        for excluded_object in $excluded_objects
        do
            if [ "$object_file" = "$excluded_object" ]; then
                excluded=1
            fi
        done
        if [ "$excluded" -eq 0 ] && [ -f "$source_file" ]; then
            printf '%s\n' "$object_file" >> "$response_file"
        fi
    done
}

append_objects "$object_root"
for object_directory in $object_directories
do
    append_objects "$object_root/$object_directory"
done
