<?php
$p1 = $_GET["p1"];                                                                                                                                              
$p2 = $_GET["p2"];                                                                                                                                              
$p3 = $_GET["p3"];                                                                                                                                              
$p4 = $_GET["p4"];

$p1=0 - $p1/1000;
$p2=0 - $p2/1000;
$p3=0 - $p3/1000;
$p4=0 - $p4/1000;

        shell_exec("echo -n '$p1,$p2,$p3,$p4' > /www/pages/iec104/data_text/id3.txt");
shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=20'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0");
shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=20'&'rtuid=2'&'p0=$p3'&'p1=$p4'&'p2=0'&'p3=0");
?>

