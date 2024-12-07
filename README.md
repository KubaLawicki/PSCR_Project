PUC - Programowalne Układy Cyfrowe - Ultrasonic Sensor
======

PMOD MAXSONAR - ultrasonic range finder with a resolution of 1 inch up to 255 inches away:
---

[Click here for more informations!](https://digilent.com/reference/pmod/pmodmaxsonar/start)

System Architecture:
-----

![Alt text](docs/PMOD_MAXSONAR.jpg "System Architecture")

Functional description:
-----

    This implementation allows to read distance value from ultrasonic sensor:
    - DISTANCE    (Offset 0x8) - 8 bit register represents distance in inches.
    - PMOD ENABLE (Offset 0xC) - 1 bit register enabling in the PMOD (high state).


Tasks:
-----

    1. Build this FPGA project, load integrated *.wic image into SD-CARD and programm FPGA using JTAG.
        a. Check SYSTEM_ID register.
        b. Enable PMOD by registers.
        c. Read different values of distance.
        d. Show simulated waveform and explain observed transactions.

    2. Implement in FPGA using SystemVerilog language Ultrasonic Visualizator with:
        a. Using 4 LEDs, implement a full-resolution visualizer whose operation involves progressively faster blinking of an LED until it remains 
           fully lit for values greater than or equal to 1/4 of the available resolution. For the subsequent LEDs, the procedure should be analogous.
        b. Add a register that will limit the MINIMUM and MAXIMUM operating range of the sensor.
        c. Replace the blinking functions of the LEDs from the previous task with increasing the brightness of the LED until it is fully lit.

    NOTES:
        a. The results of the work should be presented in simulation and on hardware.
 
Grades:
-----
    3 - 1a, 1b, 1c, 1d, 2a.
    4 - 2b.
    5 - 2c.