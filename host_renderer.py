import tkinter as tk
import serial
import struct
import sys

SERIAL_PORT = '/dev/ttyACM0'  # Different depending on OS
BAUD_RATE = 115200
VIRTUAL_MATRIX_SIZE = 100 
WINDOW_SIZE = 800
SCALE = WINDOW_SIZE / VIRTUAL_MATRIX_SIZE

try:
    sda = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0)
    print(f"Successfully connected to {SERIAL_PORT}")
except Exception as e:
    print(f"Error opening serial port: {e}")
    sys.exit(1)

# Tkinter window setup
root = tk.Tk()
root.title("CS463: Bare Metal Sensor Fusion Projection")
root.geometry(f"{WINDOW_SIZE}x{WINDOW_SIZE}")
root.configure(bg="#0F172A")

canvas = tk.Canvas(root, width=WINDOW_SIZE, height=WINDOW_SIZE, bg="#0F172A", highlightthickness=0)
canvas.pack()

# Create the polygon from 4 points as the base shape to be used
plane_polygon = canvas.create_polygon(
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    outline="#10B981",
    fill="",
    width=3,
)

# Create dots to represent the corners
corner_dots = []
for _ in range(4):
    corner_dots.append(
        canvas.create_oval(0, 0, 0, 0, fill="#EF4444", outline="")
    )


def update_frame():
    latest_points = None

    # Read all buffer data to avoid lag
    while sda.in_waiting > 0:
        byte = sda.read(1)
        if byte == b'\xFF':  # Sync byte found
            payload = sda.read(8)
            if len(payload) == 8:
                coords = struct.unpack('8b', payload)
                
                points = []
                for i in range(4):
                    x = coords[i * 2] * SCALE
                    y = coords[i * 2 + 1] * SCALE
                    points.append((x, y))
                latest_points = points

    # if frames are valid, then update points
    if latest_points:
        # Flatten the point list for tkinter
        flat_coords = []
        for point in latest_points:
            for coord in point:
                flat_coords.append(coord)

        canvas.coords(plane_polygon, *flat_coords)

        # Update the corners
        dot_radius = 6
        for i, p in enumerate(latest_points):
            canvas.coords(
                corner_dots[i],
                p[0] - dot_radius, p[1] - dot_radius,
                p[0] + dot_radius, p[1] + dot_radius
            )

    # Delay, and attemp to achieve around 60fps
    root.after(16, update_frame)


def on_closing():
    sda.close()
    root.destroy()
    print("Serial Connection and TK window Terminated.")


root.protocol("WM_DELETE_WINDOW", on_closing)

# Start the the loop here
print("Waiting for Arduino data stream...")
root.after(16, update_frame)
root.mainloop()
