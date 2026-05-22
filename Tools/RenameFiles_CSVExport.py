import os
import csv

# Folder containing the mp4 files
folder = "C:/Users/ephra/Desktop/Hydrosphaere_Monitore_Export/Versickern"

# Get mp4 files
files = sorted(
    f for f in os.listdir(folder)
    if f.endswith(".mp4")
)

new_names = []

# Rename files
for i, filename in enumerate(files, start=1):
    new_name = f"Clip_{i:03}.mp4"

    old_path = os.path.join(folder, filename)
    new_path = os.path.join(folder, new_name)

    os.rename(old_path, new_path)

    new_names.append(new_name)

# Create CSV
csv_path = os.path.join(folder, "video_list.csv")

with open(csv_path, "w", newline="", encoding="utf-8") as f:
    writer = csv.writer(f)

    # Header
    writer.writerow([
        "file",
        "dev1",
        "dev2",
        "dev3",
        "dev4",
        "dev5",
        "dev6",
        "dev7",
        "dev8",
        "comments"
    ])

    # Rows
    for name in new_names:
        writer.writerow([name, "", "", "", "", "", "", "", ""])

print("Done!")