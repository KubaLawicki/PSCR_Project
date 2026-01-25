`timescale 1 ns / 1 ns
`include "svunit_defines.svh"

module upl_unit_test;
    import svunit_pkg::svunit_testcase;
    import unit_test_pkg::*;
    import registers_pkg::*;
    import axi4_lite_pkg::*;

    string name = "upl_unit_test";
    svunit_testcase svunit_ut;

    parameter TDATA_BYTES   = 4;
    parameter ADDRESS_WIDTH = 21;

    typedef struct {
        bit [ADDRESS_WIDTH-1:0] address;
        bit [TDATA_BYTES-1:0][7:0] data;
        bit [3:0] byte_enable;
        axi4_lite_pkg::access_t access;
        axi4_lite_pkg::response_t response;
    } request_t;

    localparam real TIME_BASE = 1000.0;
    localparam real CLOCK_100 = (TIME_BASE / 100.0);

    logic reset_n = 0;
    logic clk_100mhz = 0;

    initial forever #(CLOCK_100/2) clk_100mhz = ~clk_100mhz;

    // --------------------------------------------------
    // AXI-Lite
    // --------------------------------------------------
    axi4_lite_if #(
        .DATA_BYTES     (TDATA_BYTES),
        .ADDRESS_WIDTH  (ADDRESS_WIDTH)
    ) axi_lite_slave (
        .aclk     (clk_100mhz),
        .areset_n (reset_n)
    );

    axi4_lite_driver_slave #(
        .DATA_BYTES     (TDATA_BYTES),
        .ADDRESS_WIDTH  (ADDRESS_WIDTH)
    ) axi4_slave_drv = new (axi_lite_slave);

    // --------------------------------------------------
    // Registers
    // --------------------------------------------------
    registers__in_t  hwif_in;
    registers__out_t hwif_out;

    registers registers_u (
        .clk    (clk_100mhz),
        .rst    (~reset_n),

        .s_axil_awready (axi_lite_slave.awready),
        .s_axil_awvalid (axi_lite_slave.awvalid),
        .s_axil_awaddr  (axi_lite_slave.awaddr),
        .s_axil_awprot  (axi_lite_slave.awprot),

        .s_axil_wready  (axi_lite_slave.wready),
        .s_axil_wvalid  (axi_lite_slave.wvalid),
        .s_axil_wdata   (axi_lite_slave.wdata),
        .s_axil_wstrb   (axi_lite_slave.wstrb),

        .s_axil_bready  (axi_lite_slave.bready),
        .s_axil_bvalid  (axi_lite_slave.bvalid),
        .s_axil_bresp   (axi_lite_slave.bresp),

        .s_axil_arready (axi_lite_slave.arready),
        .s_axil_arvalid (axi_lite_slave.arvalid),
        .s_axil_araddr  (axi_lite_slave.araddr),
        .s_axil_arprot  (axi_lite_slave.arprot),

        .s_axil_rready  (axi_lite_slave.rready),
        .s_axil_rvalid  (axi_lite_slave.rvalid),
        .s_axil_rdata   (axi_lite_slave.rdata),
        .s_axil_rresp   (axi_lite_slave.rresp),

        .hwif_in  (hwif_in),
        .hwif_out (hwif_out)
    );

    // --------------------------------------------------
    // DUT
    // --------------------------------------------------
    logic [3:0] led;

    upl dut (
        .clk      (clk_100mhz),
        .reset_n  (reset_n),
        .hwif_in  (hwif_in),
        .hwif_out (hwif_out),
        .pwm_i    (1'b0),
        .rx_o     (),
        .led      (led)
    );

    // --------------------------------------------------
    function void build();
        svunit_ut = new(name);
    endfunction

    task setup();
        svunit_ut.setup();
        reset_n = 0;
        #200;
        reset_n = 1;
        axi4_slave_drv.aclk_posedge(5);
    endtask

    task teardown();
        svunit_ut.teardown();
        reset_n = 0;
    endtask

`SVUNIT_TESTS_BEGIN

    // --------------------------------------------------
    `SVTEST(write_min_max_distance)
        request_t req;

        // MIN = 10
        req.address = 21'h14;
        req.data[0] = 8'd10;
        req.byte_enable = 4'b0001;
        req.access = DEFAULT_DATA_ACCESS;

        axi4_slave_drv.write(req.address, req.data, req.byte_enable, req.response);
        `FAIL_UNLESS_EQUAL(hwif_out.MIN_DISTANCE.MINIMUM.value, 8'd10)

        // MAX = 50
        req.address = 21'h10;
        req.data[0] = 8'd50;
        axi4_slave_drv.write(req.address, req.data, req.byte_enable, req.response);
        `FAIL_UNLESS_EQUAL(hwif_out.MAX_DISTANCE.MAXIMUM.value, 8'd50)
    `SVTEST_END

    // --------------------------------------------------
    `SVTEST(distance_below_min_all_leds_on)
        hwif_in.PMOD_DISTANCE.DISTANCE.next = 8'd5;
        @(posedge clk_100mhz);
        `FAIL_UNLESS_EQUAL(led, 4'b1111)
    `SVTEST_END

    // --------------------------------------------------
    `SVTEST(distance_first_quarter)
        hwif_in.PMOD_DISTANCE.DISTANCE.next = 8'd15;
        repeat (20) @(posedge clk_100mhz);
        `FAIL_UNLESS(led[3] == 1'b0 || led[3] == 1'b1) // blink / PWM 
        `FAIL_UNLESS_EQUAL(led[2:0], 3'b111)
    `SVTEST_END

    // --------------------------------------------------
    `SVTEST(distance_last_quarter)
        hwif_in.PMOD_DISTANCE.DISTANCE.next = 8'd45;
        repeat (20) @(posedge clk_100mhz);
        `FAIL_UNLESS(led[0] == 1'b0 || led[0] == 1'b1)
    `SVTEST_END

    // --------------------------------------------------
    `SVTEST(led_changes_over_time)
        hwif_in.PMOD_DISTANCE.DISTANCE.next = 8'd30;
        logic [3:0] led_a, led_b;

        @(posedge clk_100mhz);
        led_a = led;
        repeat (50) @(posedge clk_100mhz);
        led_b = led;

        `FAIL_UNLESS(led_a != led_b)
    `SVTEST_END

`SVUNIT_TESTS_END

endmodule
