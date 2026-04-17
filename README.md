# HumiditySensor

To establish ble scanning on Raspberry Pi:
1. Establish bluetooth service started
    #sudo systemctl start bluetooth.service
2. Establish RFkill unblock bluetooth interface
    #sudo rfkill hci0 unblock
3. Establish bluetooth interface started
    #sudo hciconfig hci0 up


How to scan:
    #sudo hcitool lescan

How to connect:
