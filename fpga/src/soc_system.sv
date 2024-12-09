import registers_pkg::*;

module soc_system (
    input  logic        pwm_i,
    output logic        rx_o,
    output logic [ 3:0] led_o
);

logic core_clk;
logic core_reset_n;
logic ps_irq;
assign ps_irq = '0;

logic        s_axil_awready;
logic        s_axil_awvalid;
logic [31:0] s_axil_awaddr;
logic [ 2:0] s_axil_awprot;

logic        s_axil_wready;
logic        s_axil_wvalid;
logic [31:0] s_axil_wdata;
logic [ 3:0] s_axil_wstrb;
logic [11:0] s_axil_awid;

logic        s_axil_bready;
logic        s_axil_bvalid;
logic [ 1:0] s_axil_bresp;

logic        s_axil_arready;
logic        s_axil_arvalid;
logic [31:0] s_axil_araddr;
logic [ 2:0] s_axil_arprot;

logic        s_axil_rready;
logic        s_axil_rvalid;
logic        s_axil_rlast;
logic [31:0] s_axil_rdata;
logic [ 1:0] s_axil_rresp;
logic [11:0] s_axil_arid;

registers_pkg::registers__in_t  hwif_in;
registers_pkg::registers__out_t hwif_out;

upl upl_u (
    .clk        (core_clk),
    .reset_n    (core_reset_n),

    .hwif_in    (hwif_in),
    .hwif_out   (hwif_out),

    .pwm_i      (pwm_i), // pulse width (PW) input from sensor
    .rx_o       (rx_o), // PMOD enable

    .led        (led_o)
);

registers registers_u (
    .clk                (core_clk),
    .rst                (~core_reset_n),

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

processing_system7_0 processing_system_u (
    .IRQ_F2P            (ps_irq),           // input  wire [0 : 0] IRQ_F2P
    .FCLK_CLK0          (core_clk),         // output wire FCLK_CLK0
    .FCLK_RESET0_N      (core_reset_n),     // output wire FCLK_RESET0_N

    // AXI4 - Master
    .M_AXI_GP0_ACLK     (core_clk),         // input  wire M_AXI_GP0_ACLK

    .M_AXI_GP0_AWID     (s_axil_awid),      // output wire [11 : 0] M_AXI_GP0_AWID
    .M_AXI_GP0_AWADDR   (s_axil_awaddr),    // output wire [31 : 0] M_AXI_GP0_AWADDR
    .M_AXI_GP0_AWLEN    (),                 // output wire [3 : 0] M_AXI_GP0_AWLEN
    .M_AXI_GP0_AWSIZE   (),                 // output wire [2 : 0] M_AXI_GP0_AWSIZE
    .M_AXI_GP0_AWBURST  (),                 // output wire [1 : 0] M_AXI_GP0_AWBURST
    .M_AXI_GP0_AWLOCK   (),                 // output wire [1 : 0] M_AXI_GP0_AWLOCK
    .M_AXI_GP0_AWCACHE  (),                 // output wire [3 : 0] M_AXI_GP0_AWCACHE
    .M_AXI_GP0_AWPROT   (s_axil_awprot),    // output wire [2 : 0] M_AXI_GP0_AWPROT
    .M_AXI_GP0_AWQOS    (),                 // output wire [3 : 0] M_AXI_GP0_AWQOS
    .M_AXI_GP0_AWVALID  (s_axil_awvalid),   // output wire M_AXI_GP0_AWVALID
    .M_AXI_GP0_AWREADY  (s_axil_awready),   // input  wire M_AXI_GP0_AWREADY

    .M_AXI_GP0_WID      (),                 // output wire [11 : 0] M_AXI_GP0_WID
    .M_AXI_GP0_WDATA    (s_axil_wdata),     // output wire [31 : 0] M_AXI_GP0_WDATA
    .M_AXI_GP0_WSTRB    (s_axil_wstrb),     // output wire [3 : 0] M_AXI_GP0_WSTRB
    .M_AXI_GP0_WLAST    (),                 // output wire M_AXI_GP0_WLAST
    .M_AXI_GP0_WVALID   (s_axil_wvalid),    // output wire M_AXI_GP0_WVALID
    .M_AXI_GP0_WREADY   (s_axil_wready),    // input  wire M_AXI_GP0_WREADY

    .M_AXI_GP0_BID      (s_axil_awid),      // input  wire [11 : 0] M_AXI_GP0_BID
    .M_AXI_GP0_BRESP    (s_axil_bresp),     // input  wire [1 : 0] M_AXI_GP0_BRESP
    .M_AXI_GP0_BVALID   (s_axil_bvalid),    // input  wire M_AXI_GP0_BVALID
    .M_AXI_GP0_BREADY   (s_axil_bready),    // output wire M_AXI_GP0_BREADY

    .M_AXI_GP0_ARID     (s_axil_arid),      // output wire [11 : 0] M_AXI_GP0_ARID
    .M_AXI_GP0_ARADDR   (s_axil_araddr),    // output wire [31 : 0] M_AXI_GP0_ARADDR
    .M_AXI_GP0_ARLEN    (),                 // output wire [3 : 0] M_AXI_GP0_ARLEN
    .M_AXI_GP0_ARSIZE   (),                 // output wire [2 : 0] M_AXI_GP0_ARSIZE
    .M_AXI_GP0_ARBURST  (),                 // output wire [1 : 0] M_AXI_GP0_ARBURST
    .M_AXI_GP0_ARLOCK   (),                 // output wire [1 : 0] M_AXI_GP0_ARLOCK
    .M_AXI_GP0_ARCACHE  (),                 // output wire [3 : 0] M_AXI_GP0_ARCACHE
    .M_AXI_GP0_ARPROT   (s_axil_arprot),    // output wire [2 : 0] M_AXI_GP0_ARPROT
    .M_AXI_GP0_ARQOS    (),                 // output wire [3 : 0] M_AXI_GP0_ARQOS
    .M_AXI_GP0_ARVALID  (s_axil_arvalid),   // output wire M_AXI_GP0_ARVALID
    .M_AXI_GP0_ARREADY  (s_axil_arready),   // input  wire M_AXI_GP0_ARREADY

    .M_AXI_GP0_RID      (s_axil_arid),      // input  wire [11 : 0] M_AXI_GP0_RID
    .M_AXI_GP0_RDATA    (s_axil_rdata),     // input  wire [31 : 0] M_AXI_GP0_RDATA
    .M_AXI_GP0_RRESP    (s_axil_rresp),     // input  wire [1 : 0] M_AXI_GP0_RRESP
    .M_AXI_GP0_RLAST    (s_axil_rlast),     // input  wire M_AXI_GP0_RLAST
    .M_AXI_GP0_RVALID   (s_axil_rvalid),    // input  wire M_AXI_GP0_RVALID
    .M_AXI_GP0_RREADY   (s_axil_rready)     // output wire M_AXI_GP0_RREADY
);

assign s_axil_rlast = (s_axil_rvalid & s_axil_rready);

endmodule;