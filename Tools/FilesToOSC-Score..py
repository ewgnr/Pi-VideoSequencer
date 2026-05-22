import os
import subprocess
import csv
import re

folder = r"D:\Hydrosphaere_Monitore_Export\Versickern"
output_csv = "video_sequence.csv"

ffprobe_path = r"C:\Program Files\ffmpeg\bin\ffprobe.exe"

device = 1
timeline_start = 0

video_files = sorted([
    f for f in os.listdir(folder)
    if f.lower().endswith(".mp4")
])

with open(output_csv, "w", newline="", encoding="utf-8") as csvfile:
    writer = csv.writer(csvfile, delimiter=',')
    
    writer.writerow([
        "Start",
        "Device",
        "Movie",
        "Anfang",
        "Ende"
    ])

    for file in video_files:

        full_path = os.path.join(folder, file)

        # Extract number from filename
        match = re.search(r'(\d+)', file)
        movie_number = int(match.group(1)) - 1

        # Read duration
        cmd = [
            ffprobe_path,
            "-v", "error",
            "-show_entries", "format=duration",
            "-of", "default=noprint_wrappers=1:nokey=1",
            full_path
        ]

        result = subprocess.run(
            cmd,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True
        )

        duration = round(float(result.stdout.strip()))

        # Write row
        writer.writerow([
            timeline_start,
            device,
            movie_number,
            0,
            duration
        ])

        # overlap by 1 second
        timeline_start += duration - 1

print("video_sequence.csv created.")