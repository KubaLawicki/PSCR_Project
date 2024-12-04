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
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/rdata
add wave -noupdate /upl_unit_test_runner/ut/axi_lite_slave/rresp
add wave -noupdate -divider {UPL SIGNALS}
add wave -noupdate /upl_unit_test_runner/ut/dut/clk
add wave -noupdate /upl_unit_test_runner/ut/dut/reset_n
add wave -noupdate /upl_unit_test_runner/ut/dut/hwif_out
add wave -noupdate /upl_unit_test_runner/ut/dut/led
TreeUpdate [SetDefaultTree]
WaveRestoreCursors {{Cursor 1} {278 ps} 0}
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
WaveRestoreZoom {0 ps} {1 ns}
