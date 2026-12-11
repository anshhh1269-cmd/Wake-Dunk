# Wake & Dunk

Wake & Dunk is an ESP32-S3 touchscreen alarm clock connected to a separate wireless basketball hoop. This is specifically designed for lazy sleepers like me who always ask for five more minutes after the alarm rings and then end up snoozing for way longer than planned.  

Personally, I wanted to make waking up a bit more fun, but also ensure that you do not mess up your routine. Instead of simply tapping a button and going back to sleep, you have to get out of bed, walk over to the basketball hoop, and make some insane dunks or shots to finally turn off the alarm; btw, this alarm clock has no snooze button and will surely have an annoying ringtone that you may wanna stop hearing again and again :)

# The Idea Behind It

I have always struggled with getting out of bed when my alarm rings because it's so easy to turn it off, but then those five minutes turn into an hour and then two hours. 

I thought, what if there were an alarm clock that required you to get out of bed and then eventually lose your sleep after finishing the task? 

That's where Wake & Dunk came from. I wanted to build something that combines electronics, programming, and a little bit of basketball to solve a problem I personally face every morning.

# How it Works

Wake & Dunk has two main parts: the alarm clock and the separate external basketball hoop. 

1. Alarm Clock: An ESP32-S3 touchscreen that displays the time and lets you manage your alarm
2. Alarm Activation: When the alarm goes off, the speaker starts playing and the LEDs on the top turn on
3. Basketball Challenge: Instead of simply clicking the snooze button in the middle (which is not connected to anything), you have to get up and shoot at least five hoops.
4. Wireless Communication: The hoop uses an ESP8266 to send a wireless signal to the clock when the shot is detected by those IR sensors

# Design in Fusion360

I designed the clock enclosure with components imported so it can be tested with real dimensions and fit perfectly to size. The hoop is designed separately because, honestly, I wanted to make this as portable as possible and wanted no wiring b/w the hoop and the alarm clock. **Public Link: https://a360.co/4iX2BrW**

<img width="1287" height="760" alt="Screenshot 2026-12-05 232646" src="https://github.com/user-attachments/assets/36e73a73-e911-41a0-a996-1d662d65dbcb" />

<img width="852" height="605" alt="Screenshot 2026-12-11 140053" src="https://github.com/user-attachments/assets/a655f45a-19b6-4893-94d3-52d00f816261" />

<img width="735" height="670" alt="Screenshot 2026-12-11 140119" src="https://github.com/user-attachments/assets/a6b8fc96-3d41-4a76-bce5-948ecbd6effc" />

<img width="1128" height="731" alt="Screenshot 2026-12-11 140153" src="https://github.com/user-attachments/assets/a1378606-ecc0-4c86-b292-a9ca9aab5f9e" />

# THE PCB and Schematic

<img width="1400" height="590" alt="Screenshot 2026-11-26 150806" src="https://github.com/user-attachments/assets/dc0b573e-be91-4a30-8bbc-28c0a559ccfc" />

<img width="1367" height="638" alt="Screenshot 2026-12-05 232723" src="https://github.com/user-attachments/assets/cb3aa059-dc58-4861-abdc-37833e0c9e23" />

# Wiring for The Basketball Hoop

<img width="582" height="642" alt="image" src="https://github.com/user-attachments/assets/1f9285bb-7c6d-459b-9513-50efa23f137a" />











