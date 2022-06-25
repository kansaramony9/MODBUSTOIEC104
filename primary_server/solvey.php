<?php
$p1 = $_GET["p1"];                                                                                                                                              
$p2 = $_GET["p2"];
$p1 = $p1/1000000;
$p2 = $p2/1000000;
shell_exec("echo -n '$p1,$p2' > /www/pages/iec104/data_text/id2.txt");
shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=19'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0");
?>

