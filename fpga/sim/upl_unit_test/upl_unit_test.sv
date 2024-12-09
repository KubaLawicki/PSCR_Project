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
    localparam real CLOCK_50 = (TIME_BASE / 50.00);

    logic reset_n    = 1'b0;
    logic clk_50mhz = 1'b0;

    initial forever #(CLOCK_50/2) clk_50mhz = ~clk_50mhz;

    // ----------------------------------
    // ------ Interfaces & Drivers ------
    // ----------------------------------
    axi4_lite_if #(
        .DATA_BYTES     (TDATA_BYTES),
        .ADDRESS_WIDTH  (ADDRESS_WIDTH)
    ) axi_lite_slave (
        .aclk           (clk_50mhz),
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
        .clk                (clk_50mhz),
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
    logic       pw;
    logic       rx_en;
    logic [3:0] led;

    upl dut (
        .clk        (clk_50mhz),
        .reset_n    (reset_n),

        .hwif_in    (hwif_in),
        .hwif_out   (hwif_out),

        .pw_i       (pw), // pulse width (PW) input from sensor
        .rx_o       (rx_en), // PMOD enable

        .led        (led)
    );


    // ----------------------------------------
    // ------ Ultrasonic Sensor Model  --------
    // ----------------------------------------
    logic [7:0] distance_model;

    ultrasonic_sensor_model model (
        .pw_o       (pw), // pulse width (PW) input from sensor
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

        @(posedge clk_50mhz);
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
        axi4_lite_pkg::response_t expected_response = RESPONSE_OKAY;

        // Zeros data
        for (int i=0; i<TDATA_BYTES; i++) begin 
        request.data[i] = 8'h00;
        end

        request.data[0] = $urandom_range(8'h00, 8'h0F);

        request.address = 21'h0000_0004;
        request.byte_enable = 4'b0001;
        request.access = axi4_lite_pkg::DEFAULT_DATA_ACCESS;

        $display("hwif_out.LEDS.LED.value = %0h", hwif_out.LEDS.LED.value);

        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.write_request_address(request.address);

        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.write_request_data(request.data, request.byte_enable);

        axi4_slave_drv.write_response(request.response);
        `FAIL_UNLESS_EQUAL(expected_response, request.response);

        `FAIL_UNLESS_EQUAL(hwif_out.LEDS.LED.value, request.data[0][3:0]);

        $display("hwif_out.LEDS.LED.value = %0h", hwif_out.LEDS.LED.value);

        axi4_slave_drv.aclk_posedge(20);
    `SVTEST_END

    `SVTEST(simple_read)
        request_t request;
        axi4_lite_pkg::response_t expected_response = RESPONSE_OKAY;

        request.address = 21'h0000_0000;
        request.access = axi4_lite_pkg::DEFAULT_DATA_ACCESS;

        fork
            begin
                axi4_slave_drv.read_request(request.address, request.access);
            end
            begin
                request_t captured;

                axi4_slave_drv.read_response(captured.data, captured.response);
                `FAIL_UNLESS_EQUAL(expected_response, captured.response)
                `FAIL_UNLESS_EQUAL(captured.data, 32'hABCD_1234)
                axi4_slave_drv.aclk_posedge(5);
            end
        join
    `SVTEST_END

    // `SVTEST(write_data_to_dac)
    //     request_t request;
    //     axi4_lite_pkg::response_t expected_response = RESPONSE_OKAY;

    //     logic [15:0] request_voltage_data;

    //     // Zeros data
    //     for (int i=0; i<TDATA_BYTES; i++) begin 
    //     request.data[i] = 8'h00;
    //     end

    //     request_voltage_data = $urandom;

    //     request.data[0] = request_voltage_data[ 7:0];
    //     request.data[1] = request_voltage_data[15:8];

    //     // Write Voltage Data
    //     request.address = 21'h0000_0008;
    //     request.byte_enable = 4'b0011;
    //     request.access = axi4_lite_pkg::DEFAULT_DATA_ACCESS;

    //     axi4_slave_drv.aclk_posedge();
    //     axi4_slave_drv.write_request_address(request.address);

    //     axi4_slave_drv.aclk_posedge();
    //     axi4_slave_drv.write_request_data(request.data, request.byte_enable);

    //     axi4_slave_drv.write_response(request.response);
    //     `FAIL_UNLESS_EQUAL(expected_response, request.response);

    //     // Write Voltage Data Enable
    //     request.data[0] = 8'h01;
    //     request.data[1] = '0;

    //     // Write Voltage Data
    //     request.address = 21'h0000_000C;
    //     request.byte_enable = 4'b0001;
    //     request.access = axi4_lite_pkg::DEFAULT_DATA_ACCESS;

    //     axi4_slave_drv.aclk_posedge();
    //     axi4_slave_drv.write_request_address(request.address);

    //     axi4_slave_drv.aclk_posedge();
    //     axi4_slave_drv.write_request_data(request.data, request.byte_enable);

    //     axi4_slave_drv.write_response(request.response);
    //     `FAIL_UNLESS_EQUAL(expected_response, request.response);

    //     repeat(2) @(posedge clk_50mhz);

    //     wait(spi_busy === 1'b0);

    //     @(posedge clk_50mhz);

    //     $display("Requested Voltage Value = %0h | Received Voltage Value = %0h", request_voltage_data, dac_dalue);
    //     `FAIL_UNLESS_EQUAL(dac_dalue, request_voltage_data);

    //     axi4_slave_drv.aclk_posedge(20);
    // `SVTEST_END
`SVUNIT_TESTS_END

endmodule
