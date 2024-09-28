import socket
import csv

# CSV file for data logging
csv_file = 'sensor_data.csv'
start_time = None  # Variable to store the first reading's timestamp

# Create UDP socket
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
server_address = ('', 8081)
sock.bind(server_address)

print("Listening for UDP packets on port 8081...")

with open(csv_file, mode='a', newline='') as file:
    writer = csv.writer(file)

    while True:
        # Wait to receive data
        data, _ = sock.recvfrom(1024)
        decoded_data = data.decode('utf-8')
        readings = decoded_data.split(';')[:-1]  # Remove the last empty entry
        
        for reading in readings:
            time_value, z_value = map(float, reading.split(','))
            
            # Set the reference time based on the first reading
            if start_time is None:
                start_time = time_value
            
            # Calculate elapsed time in seconds
            elapsed_time = (time_value - start_time) / 1000.0
            
            # Write elapsed time (in seconds) and z-axis value to CSV
            writer.writerow([elapsed_time, z_value])
            print(f"Received: Time = {elapsed_time:.6f} sec, Z = {z_value}")

