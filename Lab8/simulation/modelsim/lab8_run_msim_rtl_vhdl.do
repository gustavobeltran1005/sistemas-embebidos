transcript on
if {[file exists rtl_work]} {
	vdel -lib rtl_work -all
}
vlib rtl_work
vmap work rtl_work

vcom -93 -work work {C:/Users/54225/Desktop/lab8/fsm_acceso.vhd}

vcom -93 -work work {C:/Users/54225/Desktop/lab8/fsm_acceso.vhd}
vcom -93 -work work {C:/Users/54225/Desktop/lab8/tb_fsm_acceso.vhd}

vsim -t 1ps -L altera -L lpm -L sgate -L altera_mf -L altera_lnsim -L cycloneive -L rtl_work -L work -voptargs="+acc"  tb_fsm_acceso

add wave *
view structure
view signals
run -all
