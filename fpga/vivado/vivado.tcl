set top  soc_system
set part xc7z020clg400-1

create_project -force $top . -part $part

import_ip {../../src/ip/processing_system7_0.xci}
upgrade_ip [get_ips processing_system7_0]

add_files {../../common/axi4_lite/axi4_lite_pkg.sv}
add_files {../../common/axi4_lite/axi4_lite_if.sv}

add_files {../../src/rdl/registers_pkg.sv}
add_files {../../src/rdl/registers.sv}

add_files {../../src/upl.sv}
add_files {../../src/soc_system.sv}

set_property top $top [current_fileset]
set_property top_file {../../src/soc_system.sv} [current_fileset]
set_property include_dirs ../../common/axi4_lite [current_fileset]
set_property verilog_define SYNTHESIS [current_fileset]

set_property verilog_define LED_DEBUG [current_fileset]

read_xdc {../soc_system.xdc}

# -------------------------------
# Synthesize IP
# -------------------------------
synth_ip [get_ips processing_system7_0] -force

# -------------------------------
# Synthesize design
# -------------------------------
synth_design -top $top -directive RuntimeOptimized

# -------------------------------
# Optimize design
# -------------------------------
opt_design -directive Explore

# -------------
# Place design
# -------------
place_design -directive Explore

# ---------------------------------------
# physical optimization for placed design
# ---------------------------------------
phys_opt_design -directive Explore

# ------------------
# Route design
# -----------------
route_design -directive Explore

# ------------------
# Write Bitsream
# -----------------
write_bitstream -force $top.bit
write_debug_probes -force $top.ltx

exit