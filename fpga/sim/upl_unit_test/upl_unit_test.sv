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

        .hwif_out           (hwif_out)
    );

    // ----------------------------------------
    // ---------- DUT initialization ----------
    // ----------------------------------------
    logic [ 15:0] spi_data;
    logic         spi_data_valid;
    logic         spi_busy;
    logic [  3:0] led;
    logic         spi_load_dac_n;

    upl dut (
        .clk                (clk_50mhz),
        .reset_n            (reset_n),

        .hwif_out           (hwif_out),

        .spi_data           (spi_data),
        .spi_data_valid     (spi_data_valid),
        .spi_busy           (spi_busy),

        .spi_load_dac_n     (spi_load_dac_n),

        .led                (led)
    );

    // ----------------------------------------
    // -------------- SPI Master --------------
    // ----------------------------------------
    logic         spi_sclk;
    logic         spi_cs_n;
    logic         spi_dout;

    spi_master spi_master_u(
        .clk            (clk_50mhz),     // 50MHz
        .reset_n        (reset_n),

        // Data path
        .data           (spi_data),
        .data_valid     (spi_data_valid),
        .busy           (spi_busy),

        // SPI bus
        .spi_sclk       (spi_sclk),
        .spi_cs_n       (spi_cs_n),
        .spi_dout       (spi_dout)
    );

    // ----------------------------------------
    // ------------ DAC SPI Model  ------------
    // ----------------------------------------
    logic [ 15:0] dac_dalue;

    dac_spi_slave_model dac_spi_slave_model_u (
        .spi_sclk           (spi_sclk),
        .spi_cs_n           (spi_cs_n),
        .spi_din            (spi_dout),

        .spi_load_dac_n     (spi_load_dac_n),

        .dac_dalue          (dac_dalue)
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

    `SVTEST(write_data_to_dac)
        request_t request;
        axi4_lite_pkg::response_t expected_response = RESPONSE_OKAY;

        logic [15:0] request_voltage_data;

        // Zeros data
        for (int i=0; i<TDATA_BYTES; i++) begin 
        request.data[i] = 8'h00;
        end

        request_voltage_data = $urandom;

        request.data[0] = request_voltage_data[ 7:0];
        request.data[1] = request_voltage_data[15:8];

        // Write Voltage Data
        request.address = 21'h0000_0008;
        request.byte_enable = 4'b0011;
        request.access = axi4_lite_pkg::DEFAULT_DATA_ACCESS;

        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.write_request_address(request.address);

        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.write_request_data(request.data, request.byte_enable);

        axi4_slave_drv.write_response(request.response);
        `FAIL_UNLESS_EQUAL(expected_response, request.response);

        // Write Voltage Data Enable
        request.data[0] = 8'h01;
        request.data[1] = '0;

        // Write Voltage Data
        request.address = 21'h0000_000C;
        request.byte_enable = 4'b0001;
        request.access = axi4_lite_pkg::DEFAULT_DATA_ACCESS;

        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.write_request_address(request.address);

        axi4_slave_drv.aclk_posedge();
        axi4_slave_drv.write_request_data(request.data, request.byte_enable);

        axi4_slave_drv.write_response(request.response);
        `FAIL_UNLESS_EQUAL(expected_response, request.response);

        repeat(2) @(posedge clk_50mhz);

        wait(spi_busy === 1'b0);

        @(posedge clk_50mhz);

        $display("Requested Voltage Value = %0h | Received Voltage Value = %0h", request_voltage_data, dac_dalue);
        `FAIL_UNLESS_EQUAL(dac_dalue, request_voltage_data);

        axi4_slave_drv.aclk_posedge(20);
    `SVTEST_END
`SVUNIT_TESTS_END

endmodule
