<?php
/* device summary */
function getUptime()
{

    $uptime = shell_exec("uptime"); //returns  "11:34:52 up 18 days, 20:15,  1 user,  load average: 0.10, 0.14, 0.14"
    $arr1 = explode(",", $uptime);
    $arr = explode("up", $arr1[0]); //spliting to ["11:34:52 "," 18 days"] from "11:34:52 up 18 days, 20:15,  1 user,  load average: 0.10, 0.14, 0.14"
    $timeArr = explode(":", trim($arr[0])); // splitting time to [hr,min,sec]
    $uptimeString = trim($arr[1]) . ", " . $timeArr[0] . " hour, " . $timeArr[1] . " minutes, " . $timeArr[2] . " seconds"; //converting time to e.g. "3 days, 1 hour, 15 minutes, 48 seconds" this format

    return $uptimeString;
}

function getSystemTime()
{
    // return date("D, d M Y H:i:s "); //return time in e.g."Thu, 04 Feb 2021 06:48:45" this format
    $date = shell_exec('date');

    return trim($date);
}

function getRamUsage()
{
    $ram = shell_exec('free | grep Mem | awk \'{print $3/$2 * 100.0}\'');
    return trim($ram);
}

function getMemoryUsage()
{
    $memory = shell_exec('df -h | sed \'2q;d\' | tr -s \' \' | cut -d \' \' -f 3');
    return $memory;
}

function getCPUUsage()
{
    $out = shell_exec('top -n 1 -b | awk \'/^CPU/{print $2}\'');

    return trim($out);
}

function getDeviceDetails()
{
    $deviceDetails = simplexml_load_file("devicesummary.xml");
    return $deviceDetails;
}

function updateDeviceName($updatedName)
{
    try {
        $deviceDetails = simplexml_load_file("devicesummary.xml");

        $deviceDetails->devicename = $updatedName;
        if ($deviceDetails->asXML("devicesummary.xml")) {
            return "success";
        }
    } catch (Exception $e) {
        return "Error! " . $e->getMessage();
    }
    return "fail";

}
/* device summary ends*/
