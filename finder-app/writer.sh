#!/bin/sh

# Accepts the following arguments: the first argument is a full path to a file (including filename) 
# on the filesystem, referred to below as writefile; the second argument is a text string which will be written within this file, referred to below as writestr


# Exits with value 1 error and print statements if any of the arguments above were not specified

# if [ $# -ne 2 ]
# then
#   echo "Usage: $0 <argument1> <argument2>"
#   exit 1
# fi

WRITEFILE=$1
WRITESTR=$2

# Creates a new file with name and path writefile with content writestr, overwriting any existing file and creating the path if it doesn’t exist. 
# Exits with value 1 and error print statement if the file could not be created.

# mkdir -p "$(dirname "$WRITEFILE")" || {
#   echo "Error: Could not create directory for $WRITEFILE" >&2
#   exit 1
# }

# echo "$WRITESTR" > "$WRITEFILE"
# if [ ! $? -eq 0 ]
# then
#   echo "File could not be created"
#   exit 1
# fi

make clean
make
./writer "$WRITEFILE" "$WRITESTR"