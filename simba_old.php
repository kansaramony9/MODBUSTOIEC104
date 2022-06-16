<?php
$id = $_GET["id"];
$p0 = $_GET["p0"];                                                               
$p1 = $_GET["p1"];                                                               
$p2 = $_GET["p2"];                                                               
$p3 = $_GET["p3"];                                                               

if($id == 66)
{
        $p0=$p0;
	$p1=$p1;
        $p2=$p2;
        $p3=$p3;
	$p0=round($p0,3);
        $p1=round($p1,3);
        $p2=round($p2,3);
	$p3=round($p3,3);
        shell_exec("echo -n '$p0|$p1|$p2|$p3' >/home/root/simba.txt");
        exec("echo -n 1 >/home/root/dip30.txt");
        exec("echo -n 1 >/home/root/update30.txt");


}
