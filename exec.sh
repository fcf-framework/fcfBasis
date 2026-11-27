#find . -name "*Predefinition.hpp" -type f | while read file; do
#  newfile="${file/Predefinition/Predecl}"
#  mv "$file" "$newfile"
#  echo "Renamed: $file -> $newfile"
#done

#find . -name "*.hpp" -o -name "*.cpp" -type f | while read file; do
#  sed -i 's/Predefinition\.hpp/Predecl.hpp/g' $file
#  echo "Change: $file"
#done

