# ===========================================================================
# run_vivado.tcl — LED-vs-Distance simulation using Vivado xsim
#
# Usage (run from fpga/sim/led_distance_tb/):
#   vivado -mode batch -source run_vivado.tcl
#
# Prerequisites:
#   Auto-generated register files must exist at:
#     fpga/src/rdl/registers_pkg.sv
#     fpga/src/rdl/registers.sv
# ===========================================================================

# Resolve paths relative to this script's location
set script_dir  [file dirname [file normalize [info script]]]
set sim_dir     $script_dir
set src_dir     [file normalize "$script_dir/../../src"]
set common_dir  [file normalize "$script_dir/../../common"]
set sim_common  [file normalize "$script_dir/../common"]

# --- Create in-memory project ------------------------------------------------
create_project -in_memory -part xc7z020clg400-1
set_property target_simulator XSim [current_project]

# --- Add source files ---------------------------------------------------------
set sim_sources [list \
    "$src_dir/rdl/registers_pkg.sv"               \
    "$src_dir/rdl/registers.sv"                    \
    "$common_dir/axi4_lite/axi4_lite_pkg.sv"       \
    "$common_dir/axi4_lite/axi4_lite_if.sv"        \
    "$src_dir/pmod_interface.sv"                   \
    "$src_dir/upl.sv"                              \
    "$sim_common/ultasonic_sensor_model.sv"         \
    "$sim_dir/led_distance_tb.sv"                  \
]

foreach f $sim_sources {
    if {![file exists $f]} {
        puts "ERROR: source file not found: $f"
        exit 1
    }
    add_files -fileset sim_1 $f
}

# Mark all as SystemVerilog
set_property file_type SystemVerilog [get_files -of_objects [get_filesets sim_1]]

# Include directory for modport.svh (included by axi4_lite_if.sv)
set_property include_dirs [list "$common_dir/axi4_lite"] [get_filesets sim_1]

# --- Configure simulation ----------------------------------------------------
set_property top led_distance_tb [get_filesets sim_1]
set_property top_lib xil_defaultlib [get_filesets sim_1]

# Run until $finish
set_property -name {xsim.simulate.runtime} -value {all} -objects [get_filesets sim_1]

# Optional: log all signals for waveform viewing
# set_property -name {xsim.simulate.log_all_signals} -value {true} -objects [get_filesets sim_1]

# --- Launch -------------------------------------------------------------------
puts "============================================"
puts " Launching LED-vs-Distance simulation"
puts "============================================"

launch_simulation

puts "============================================"
puts " Simulation complete"
puts "============================================"
