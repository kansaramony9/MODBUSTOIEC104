<?php
function uptime()
{
    $uptime = shell_exec("uptime"); //returns  "11:34:52 up 18 days, 20:15,  1 user,  load average: 0.10, 0.14, 0.14"
    $arr = explode("up", explode(",", $uptime)[0]); //spliting to ["11:34:52 "," 18 days"] from "11:34:52 up 18 days, 20:15,  1 user,  load average: 0.10, 0.14, 0.14"
    $timeArr = explode(":", trim($arr[0])); // splitting time to [hr,min,sec]
    $uptimeString = trim($arr[1]) . ", " . $timeArr[0] . " hour, " . $timeArr[1] . " minutes, " . $timeArr[2] . " seconds"; //converting time to e.g. "3 days, 1 hour, 15 minutes, 48 seconds" this format
    echo $uptimeString;
}
