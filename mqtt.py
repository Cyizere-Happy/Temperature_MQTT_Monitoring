import serial
import paho.mqtt.client as mqtt

SERIAL_PORT = "COM11"      
BAUD_RATE = 9600

MQTT_BROKER = "157.173.101.159"
MQTT_PORT = 1883
MQTT_TOPIC = "spe/temperature"

client = mqtt.Client()
client.connect(MQTT_BROKER, MQTT_PORT, 60)

ser = serial.Serial(SERIAL_PORT, BAUD_RATE)

print("Listening for temperature data...")

while True:
    line = ser.readline().decode().strip()

    if line.startswith("TEMP,"):
        temp = line.split(",")[1]

        print("Temperature:", temp)

        client.publish(MQTT_TOPIC, temp)