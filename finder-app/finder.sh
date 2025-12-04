#!/bin/sh

# STEP 1: Accepts the following runtime arguments: the first argument is a path to a directory on 
# the filesystem, referred to below as filesdir; 
# the second argument is a text string which will be searched within these files, 
# referred to below as searchstr
#
# Step 2: Exits with return value 1 error 
# and print statements if any of the parameters above were not specified

if [ $# -ne 2 ]
then
  echo "Usage: $0 <argument1> <argument2>"
  exit 1
fi

FILESDIR=$1
SEARCHSTR=$2

# STEP 3: Exits with return value 1 error and print statements if filesdir does not represent a directory on the filesystem
if [ ! -d "$FILESDIR" ]; then
  echo "'$FILESDIR' is not an existing directory."
  exit 1
fi

# STEP 4: Prints a message "The number of files are X and the number of matching lines are Y" 
# where X is the number of files in the directory and all subdirectories and Y is the number 
# of matching lines found in respective files, 
# where a matching line refers to a line which contains searchstr 
# (and may also contain additional content).
FILECOUNT=$(find "$FILESDIR" -type f | wc -l)
TOTAL_FILES_MATCHING=0

# Find all regular files and iterate through them
for FILE in $(find "$FILESDIR" -type f); do
  #echo "Iterate file: $FILE"
  MATCHING_LINES=$(grep -c "$SEARCHSTR" "$FILE")
  if [ "$MATCHING_LINES" -gt 0 ]; 
  then
    #echo "Find file: $FILE with matching $SEARCHSTR lines: $MATCHING_LINES"
    TOTAL_FILES_MATCHING=$((TOTAL_FILES_MATCHING + 1))
  fi
done

echo "The number of files are $FILECOUNT and the number of matching lines are $TOTAL_FILES_MATCHING"