#!/bin/bash

if [ $# -lt 6 ]; then
  echo "Usage: $0 <input, vid+audio> <output.rgb> <output.wav> <width> <height> <framerate>"
  exit 1
fi



rm "$2" "$3"
ffmpeg -i "$1" -r $6 -vf "scale=$4:$5" -pix_fmt rgb24 -f rawvideo "$2"
ffmpeg -i "$1" -ar 48000 -ac 1 -c:a pcm_s16le "$3"
./bin/headeradder "$2" "$2.tmp" $4 $5 $6
rm "$2"
mv "$2.tmp" "$2"


echo "Syntax of your command should be: ./vidplay \"$2\" \"$3\""
