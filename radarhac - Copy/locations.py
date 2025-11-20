import time
import matplotlib.pyplot as plt
import math

FILE_PATH = r"C:\Users\linib\OneDrive\Documents\GitHub\radarhac\output.txt"

plt.ion()
fig, ax = plt.subplots(figsize=(6,6))

previous_yaw = 0.0  # initialize

while True:
    try:
        with open(FILE_PATH, "r") as f:
            lines = f.readlines()
    except FileNotFoundError:
        print("File not found, waiting...")
        time.sleep(0.5)
        continue

    # Initialize containers
    coords = []
    player_x = player_y = player_yaw = None

    for i, line in enumerate(lines):
        line = line.strip()
        if not line:
            continue
        try:
            # Split line into components
            parts = line.split(",")
            x = float(parts[0])
            y = float(parts[1])

            # First line is the player
            if i == 0:
                player_x = x
                player_y = y
                player_yaw = float(parts[2]) if len(parts) > 2 else 0.0
                print(player_yaw)
            else:
                coords.append((x, y))  # other players
        except ValueError:
            print(f"Skipping malformed line: {line}")
            continue

    # Skip loop if no coordinates
    if player_x is None or player_y is None:
        time.sleep(0.1)
        continue

    # Calculate relative positions
    rel_coords = [(x - player_x, y - player_y) for x, y in coords]

    # Calculate delta_yaw based on player rotation
    theta = -math.radians(player_yaw)  # rotate by absolute yaw!

    rotated_coords = [
    (x * math.cos(theta -45) - y * math.sin(theta -45),
     x * math.sin(theta -45) + y * math.cos(theta -45))
    for x, y in rel_coords
]

    # Plotting
    ax.clear()
    ax.set_title("Radar (Yaw Adaptive)")
    ax.set_xlabel("X Relative")
    ax.set_ylabel("Y Relative")
    ax.grid(True)
    ax.set_aspect('equal', adjustable='box')

    # Draw radar circle
    circle_radius = max(max(abs(x) for x,_ in rotated_coords), max(abs(y) for _,y in rotated_coords), 5) + 1
    circle = plt.Circle((0, 0), circle_radius, color='grey', fill=False, linestyle='--')
    ax.add_patch(circle)

    # Plot other players
    for i, (x, y) in enumerate(rotated_coords):
        ax.scatter(x, y, c='red', marker='o', s=50)
        ax.text(x, y, str(i+1), color='black', fontsize=8)

    # Plot player
    ax.scatter(0, 0, c='blue', marker='o', s=100, label="You")  # always origin
    ax.legend(loc="upper right")

    ax.set_xlim(-circle_radius, circle_radius)
    ax.set_ylim(-circle_radius, circle_radius)

    plt.pause(0.1)
    time.sleep(0.1)
