`timescale 1 ps / 1 ps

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

    localparam real TIME_BASE = 1000000.0;
    localparam real CLOCK_100 = (TIME_BASE / 100.00);

    logic reset_n   = 1'b0;
    logic clk_100mhz = 1'b0;

    initial forever #(CLOCK_100/2) clk_100mhz = ~clk_100mhz;

    // ----------------------------------
    // ------ Interfaces & Drivers ------
    // ----------------------------------
    axi4_lite_if #(
        .DATA_BYTES     (TDATA_BYTES),
        .ADDRESS_WIDTH  (ADDRESS_WIDTH)
    ) axi_lite_slave (
        .aclk           (clk_100mhz),
        .areset_n       (reset_n)
    );

    axi4_lite_driver_slave #(
        .DATA_BYTES     (TDATA_BYTES),
        .ADDRESS_WIDTH  (ADDRESS_WIDTH)
    ) axi4_slave_drv = new (axi_lite_slave);

    // ----------------------------------------
    // ------- Registers initialization -------
    // ----------------------------------------
    registers_pkg::registers__out_t hwif_out;
    registers_pkg::registers__in_t  hwif_in;

    logic                     s_axil_awready;
    logic                     s_axil_awvalid;
    logic [ADDRESS_WIDTH-1:0] s_axil_awaddr;
    logic [ 2:0]              s_axil_awprot;

    logic                     s_axil_wready;
    logic                     s_axil_wvalid;
    logic [31:0]              s_axil_wdata;
    logic [ 3:0]              s_axil_wstrb;

    logic                     s_axil_bready;
    logic                     s_axil_bvalid;
    logic [ 1:0]              s_axil_bresp;

    logic                     s_axil_arready;
    logic                     s_axil_arvalid;
    logic [ADDRESS_WIDTH-1:0] s_axil_araddr;
    logic [ 2:0]              s_axil_arprot;

    logic                     s_axil_rready;
    logic                     s_axil_rvalid;
    logic [31:0]              s_axil_rdata;
    logic [ 1:0]              s_axil_rresp;

    assign axi_lite_slave.awready = s_axil_awready;
    assign s_axil_awvalid = axi_lite_slave.awvalid;
    assign s_axil_awaddr  = axi_lite_slave.awaddr;
    assign s_axil_awprot  = axi_lite_slave.awprot;

    assign axi_lite_slave.wready = s_axil_wready;
    assign s_axil_wvalid = axi_lite_slave.wvalid;
    assign s_axil_wdata  = axi_lite_slave.wdata;
    assign s_axil_wstrb  = axi_lite_slave.wstrb;

    assign s_axil_bready = axi_lite_slave.bready;
    assign axi_lite_slave.bvalid = s_axil_bvalid;
    assign axi_lite_slave.bresp  = s_axil_bresp;

    assign axi_lite_slave.arready = s_axil_arready;
    assign s_axil_arvalid = axi_lite_slave.arvalid;
    assign s_axil_araddr  = axi_lite_slave.araddr;
    assign s_axil_arprot  = axi_lite_slave.arprot;

    assign s_axil_rready = axi_lite_slave.rready;
    assign axi_lite_slave.rvalid = s_axil_rvalid;
    assign axi_lite_slave.rdata  = s_axil_rdata;
    assign axi_lite_slave.rresp  = s_axil_rresp;

    registers registers_u (
        .clk                (clk_100mhz),
        .rst                (~reset_n),

        .s_axil_awready     (s_axil_awready),
        .s_axil_awvalid     (s_axil_awvalid),
        .s_axil_awaddr      (s_axil_awaddr),
        .s_axil_awprot      (s_axil_awprot),
        .s_axil_wready      (s_axil_wready),
        .s_axil_wvalid      (s_axil_wvalid),
        .s_axil_wdata       (s_axil_wdata),
        .s_axil_wstrb       (s_axil_wstrb),
        .s_axil_bready      (s_axil_bready),
        .s_axil_bvalid      (s_axil_bvalid),
        .s_axil_bresp       (s_axil_bresp),
        .s_axil_arready     (s_axil_arready),
        .s_axil_arvalid     (s_axil_arvalid),
        .s_axil_araddr      (s_axil_araddr),
        .s_axil_arprot      (s_axil_arprot),
        .s_axil_rready      (s_axil_rready),
        .s_axil_rvalid      (s_axil_rvalid),
        .s_axil_rdata       (s_axil_rdata),
        .s_axil_rresp       (s_axil_rresp),

        .hwif_in            (hwif_in),
        .hwif_out           (hwif_out)
    );

    // ----------------------------------------
    // ---------- DUT initialization ----------
    // ----------------------------------------
    logic       pwm;
    logic       rx_en;
    logic [3:0] led;

    upl dut (
        .clk        (clk_100mhz),
        .reset_n    (reset_n),

        .hwif_in    (hwif_in),
        .hwif_out   (hwif_out),

        .pwm_i      (pwm), // pulse width (PW) input from sensor
        .rx_o       (rx_en), // PMOD enable

        .led        (led)
    );


    // ----------------------------------------
    // ------ Ultrasonic Sensor Model  --------
    // ----------------------------------------
    logic [7:0] distance_model = '0;

    ultrasonic_sensor_model model (
        .pwm_o      (pwm), // pulse width (PW) input from sensor
        .rx_i       (rx_en), // PMOD enable
        .distance   (distance_model)
    );

    function void build();
        svunit_ut = new(name);
    endfunction

    task setup();
        svunit_ut.setup();
        reset_n = 1'b0;
        #120;
        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.reset();

        @(posedge clk_100mhz);
        reset_n = 1'b1;

        axi4_slave_drv.aclk_posedge();
    endtask

    task teardown();
        svunit_ut.teardown();
        reset_n = 1'b0;
        axi4_slave_drv.reset();
    endtask

`SVUNIT_TESTS_BEGIN
    `SVTEST(simple_write)
        request_t request;
        request_t captured;

        axi4_lite_pkg::response_t expected_response = RESPONSE_OKAY;

        // Set distance in model
        distance_model = $urandom;

        // Zeros data
        for (int i=0; i<TDATA_BYTES; i++) begin 
        request.data[i] = 8'h00;
        end

        request.data[0] = 8'h01;

        request.address = 21'h0000_000C;
        request.byte_enable = 4'b0001;
        request.access = axi4_lite_pkg::DEFAULT_DATA_ACCESS;

        $display("rx_en = %0h", rx_en);

        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.write_request_address(request.address);

        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.write_request_data(request.data, request.byte_enable);

        axi4_slave_drv.write_response(request.response);
        `FAIL_UNLESS_EQUAL(expected_response, request.response);

        `FAIL_UNLESS_EQUAL(rx_en, request.data[0][0]);

        $display("rx_en = %0h", rx_en);

        wait(dut.distance_valid);

        axi4_slave_drv.aclk_posedge(10);

        // Read distance value
        request.address = 21'h0000_0008;
        request.access = axi4_lite_pkg::DEFAULT_DATA_ACCESS;

        fork
            begin
                axi4_slave_drv.read_request(request.address, request.access);
            end
            begin
                axi4_slave_drv.read_response(captured.data, captured.response);
                `FAIL_UNLESS_EQUAL(expected_response, captured.response)
                `FAIL_UNLESS_EQUAL(captured.data[0], distance_model)
                axi4_slave_drv.aclk_posedge(5);
            end
        join

        $display("Captured distance data = %0d | Distance model data = %0d", captured.data[0], distance_model);

        axi4_slave_drv.aclk_posedge(100);

    `SVTEST_END

`SVUNIT_TESTS_END

endmodule
