transcript on

vlib work
vmap work

vlog -sv -work work {../../src/rdl/registers_pkg.sv}
vlog -sv -work work {../../src/rdl/registers.sv}

vlog -sv -work work {../../common/axi4_lite/axi4_lite_pkg.sv}
vlog -sv -work work {../../common/axi4_lite/axi4_lite_if.sv}

vlog -sv -work work +incdir+../../common/axi4_lite {../../common/axi4_lite/unit_test_pkg.sv}

vlog -sv -work work +incdir+../../common/axi4_lite {../../src/pmod_interface.sv}

vlog -sv -work work +incdir+../../common/axi4_lite {../../src/upl.sv}

vlog -sv -work work {../common/ultasonic_sensor_model.sv}

vlog -sv -work work +incdir+../svunit_base {../svunit_base/svunit_pkg.sv}

vlog -sv -work work +incdir+../svunit_base {./upl_unit_test.sv}

vlog -sv -work work +incdir+../svunit_base {./upl_unit_test_runner.sv}

vsim \
-suppress 12003,8386,8440 \
-t 1ps \
-L work \
-sv_seed random \
-voptargs="+acc" \
upl_unit_test_runner

do wave.do

view structure
view signals
run -all
