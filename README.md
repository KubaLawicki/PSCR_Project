PUC - Programowalne Układy Cyfrowe
======

SoC System FPGA Project

Workspace
---------
    1. linux - workspace for linux image
    2. fpga  - fpga project
        - doc             - documentation directory
        - src             - RTL source files with RDL
        - sim             - unit tests in SystemVerilog using SVUnit framework included
        - common          - AXI4-Lite interface files
        - vivado          - Required files to create Vivado project
    3. README.md - this read me file in MarkDown format

Create SSH key
-----

[Click here for more informations!](http://www.ue.eti.pg.gda.pl/fpgalab_new/index.php?id=generating-ssh-key&lang=pl)

Clone repository:
-----

    git clone git@git.pg.edu.pl:ksme/puc-lab.git


Build FGPA image:
-----

Change current location to repository directory:

    cd puc-lab/fpga

Generate RDL source files:

    peakrdl regblock ./src/registers.rdl -o ./src/rdl/ --cpuif axi4-lite-flat

Change current location to vivado directory:

    cd vivado

Create work directory:

    mkdir work

Change current location to work directory:

    cd work

Create vivado project and build fpga image:

    vivado -mode tcl -source ../vivado.tcl

Open project in Vivado GUI:

    vivado soc_system.xpr &

Add integrated logic analyzer (ChipScope):

[Click here for more informations!](TBD...(HTML))

Program FPGA Board by JTAG:

[Click here for more informations!](http://www.ue.eti.pg.gda.pl/fpgalab_new/index.php?id=programming-fpga-board-remotely-by-jtag&lang=pl)

Simulation UPL
-----

Change current location to sim and unit test directory:

    cd sim/upl_unit_test

Run simulation in GUI mode:

    vsim -do run.do

Run simulation in console mode:

    vsim -c -do run.do

AXI register  access
-----

See to Zynq 7000 SoC Technical Reference Manual to 'System Addresses' in chapter 4.

[Click here for more informations!](https://docs.amd.com/r/en-US/ug585-zynq-7000-SoC-TRM/System-Addresses) 

Open Serial Console (bitrate 115200, no-parity, stop-bit 1):

    user:root | pass:root

Read SYSTEM_ID register:

    sudo devmem 0x40000000

Write to LEDS register:

    sudo devmem 0x40000004 8 0x0f

Build Linux image:
-----

Configure Petalinux tools:

    source /eda/petalinux-v2022.1/settings.sh

Create Petalinux project "puc-lab-linux":

    cd linux
    petalinux-create -t project -s /eda/petalinux_bsp/Zybo-Z7-20-Petalinux-2022-1.bsp -n puc-lab-linux

Configure created project:

    umask a+rx u+rwx ./puc-lab-linux
    cd puc-lab-linux
    petalinux-config

Modify following settings:
    
    YOCTO  setting ->
                         Enbale  sstate cache  internet feeds. (Don't select this option )
    Linux Components Selection  ---> 
        u-boot (remote)  ---> 
                         ext-local-src (Select that option)
    Save+Exit
    
Compile Petalinux project:

    petalinux-build

Create BOOT.BIN file - !!! IMPORTANT !!! make sure that FPGA image soc_system.bin is ready!:

    petalinux-package --boot --fsbl ./images/linux/zynq_fsbl.elf --fpga  ../../fpga/vivado/work/soc_system.bit --u-boot --force

Create SD card WIC image:

    petalinux-package --wic --bootfiles "BOOT.BIN image.ub system.dtb boot.scr" --rootfs-file ./images/linux/rootfs.tar.gz

Size of WIC image is over 6GB, ZIP created WIC image to minimize coping time, copy it to local machine, extract and program it to SD card.

    cd images/linux/
    zip petalinux-sdimage.wic.zip petalinux-sdimage.wic
