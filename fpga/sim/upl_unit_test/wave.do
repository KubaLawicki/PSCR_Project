onerror {resume}
quietly WaveActivateNextPane {} 0
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/aclk
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/areset_n
add wave -noupdate -divider {AXI WRITE ADDRESS}
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/awvalid
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/awready
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/awaddr
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/awprot
add wave -noupdate -divider {AXI WRITE DATA}
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/wvalid
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/wready
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/wdata
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/wstrb
add wave -noupdate -divider {AXI WRITE RESPONSE}
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/bvalid
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/bready
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/bresp
add wave -noupdate -divider {AXI READ ADDRESS}
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/arvalid
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/arready
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/araddr
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/arprot
add wave -noupdate -divider {AXI READ DATA}
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/rvalid
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/rready
add wave -noupdate -radix unsigned /upl_unit_test_runner/ut/axi_lite_slave/rdata
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/rresp
add wave -noupdate -divider DUT
add wave -noupdate /upl_unit_test_runner/ut/dut/clk
add wave -noupdate /upl_unit_test_runner/ut/dut/reset_n
add wave -noupdate /upl_unit_test_runner/ut/dut/pw_i
add wave -noupdate /upl_unit_test_runner/ut/dut/rx_o
add wave -noupdate -radix unsigned /upl_unit_test_runner/ut/dut/distance
add wave -noupdate /upl_unit_test_runner/ut/dut/distance_valid
add wave -noupdate -divider {PMOD Interface}
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/clk
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/reset_n
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pwm_i
add wave -noupdate -radix unsigned /upl_unit_test_runner/ut/dut/pmod_interface_inst/distance
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/distance_valid
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pwm_sync0
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pwm_sync1
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pwm_synchronized
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pwm
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pwm_ff
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pwm_r_edge
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pwm_f_edge
add wave -noupdate -radix unsigned /upl_unit_test_runner/ut/dut/pmod_interface_inst/inch_counter
add wave -noupdate -radix unsigned /upl_unit_test_runner/ut/dut/pmod_interface_inst/period_counter
add wave -noupdate /upl_unit_test_runner/ut/dut/pmod_interface_inst/pulse_start
TreeUpdate [SetDefaultTree]
WaveRestoreCursors {{Cursor 1} {1764245000 ps} 0}
quietly wave cursor active 1
configure wave -namecolwidth 150
configure wave -valuecolwidth 100
configure wave -justifyvalue left
configure wave -signalnamewidth 1
configure wave -snapdistance 10
configure wave -datasetprefix 0
configure wave -rowmargin 4
configure wave -childrowmargin 2
configure wave -gridoffset 0
configure wave -gridperiod 1
configure wave -griddelta 40
configure wave -timeline 0
configure wave -timelineunits ps
update
WaveRestoreZoom {1764131867 ps} {1764358133 ps}
