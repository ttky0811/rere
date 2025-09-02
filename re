import network
import time
from umqtt.simple import MQTTClient
from machine import Pin

# --- WiFi ---
SSID = "ttky"
PASSWORD = "12345678"

# --- MQTT ---
MQTT_SERVER = "broker.hivemq.com"
MQTT_TOPIC = b"ttky"

# --- LEDs ---
blue_led = Pin(25, Pin.OUT)    # Lettuce
yellow_led = Pin(26, Pin.OUT)  # Cabbage
red_led = Pin(27, Pin.OUT)     # Radish

def connect_wifi():
    wlan = network.WLAN(network.STA_IF)
    wlan.active(True)
    wlan.connect(SSID, PASSWORD)
    while not wlan.isconnected():
        time.sleep(0.5)
    print("WiFi connected:", wlan.ifconfig())

def sub_cb(topic, msg):
    vegetable = msg.decode().strip()
    print("Received:", vegetable)

    # Turn off all LEDs first
    blue_led.value(0)
    yellow_led.value(0)
    red_led.value(0)

    if vegetable == "Lettuce":
        blue_led.value(1)

    elif vegetable == "Cabbage":
        yellow_led.value(1)

    elif vegetable == "Radish":
        red_led.value(1)

    else:
        print("Unknown vegetable:", vegetable)

def main():
    connect_wifi()
    client = MQTTClient("clientId-2AzeHsab91", MQTT_SERVER)
    client.set_callback(sub_cb)
    client.connect()
    client.subscribe(MQTT_TOPIC)
    print("Subscribed to", MQTT_TOPIC)

    while True:
        client.wait_msg()  # Wait for MQTT message
        time.sleep(0.1)

main()
