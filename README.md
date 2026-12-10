# Wi-Fi-Scanner
This project allows you to scan your WPA2-Enterprise Wi-Fi with an ESP32. The data gets send to your PC which stores it and can visualize it on a plan of your building.

# Software
The software is completly written in Rust. It is my first Rust project, so the code should not be taken as an example for good coding.  
The backend Listens on port `7878` for a TCP connection. Establishing a connection will create a thread which will be terminated, when it recieves no data or "heartbeat" for more than 15 seconds. The measured data will be stored in a Database.

## Visualization
The visualization is done via vectorgraphics. Each room should get its own polygon to fit its form. These polygon get the name of the room. The software reads the vectorgraphic to display the scans and will pass the list of the rooms over to the esp32.

# Scanner
The Scanner can be used with an 16x1 LCD screen and 5 Buttons. It recieves the list of the rooms by the backend.

## Buttons
- Left: Room-list back
- Right: Room-list forward
- Center: Scan
- Top: Unused
- Lower: Unused

## Measured data
- SSID (String)
- Room (String)
- Multifrequency (Bool)
- RSSI (Integer)
- Channel (Integer)
- Speed (Integer)
- Date (String)
- Time (String)
