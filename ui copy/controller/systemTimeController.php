<?php
function getNTPStatusForIMX6ULL()
{
    $out = shell_exec('timedatectl | grep "Network time on"');

    if (empty($out)) {
        $out = shell_exec('timedatectl | grep "NTP enabled"');

    }
    $ntpStatus = trim(explode(":", trim($out))[1]);
    if ($ntpStatus === "yes") {
        return "true";
    }
    return "false";
}

function getNTPStatusForIMX7ULL()
{
    $out = shell_exec('timedatectl | grep "NTP service"');

    // if (empty($out)) {
    //     $out = shell_exec('timedatectl | grep "NTP enabled"');

    // }
    $ntpStatus = trim(explode(":", trim($out))[1]);
    if ($ntpStatus === "active") {
        return "true";
    }
    return "false";
}
function updateNTPStatus($ntpStatus)
{

    $out = shell_exec('timedatectl set-ntp ' . $ntpStatus); //writes '1' for on and '0' for off

    $deviceDetails = simplexml_load_file("devicesummary.xml");
    $deviceDetails->ntp = $ntpStatus;
    $deviceDetails->asXML("devicesummary.xml"); //updates ntp status in .xml file also

    if (empty($out)) {
        return "success";
    }
    return "fail";
}

function getTimeZone()
{
    $out = shell_exec('timedatectl | grep "Time zone"');
    $temp = explode(":", trim($out))[1];
    $timezone = explode(" ", $temp)[1];
    return $timezone;
}

function updateTimeZone($out_zone)
{
    // $out = shell_exec('cp /usr/share/zoneinfo/' . $out_zone . ' /etc/localtime');
    $out = shell_exec('timedatectl set-timezone ' . $out_zone);
    if (empty($out)) {
        return "success";
    }
    return "fail";
}

function setSystemTime($sysTime)
{
    // $out = shell_exec('cp /usr/share/zoneinfo/' . $out_zone . ' /etc/localtime');
    $out = shell_exec('timedatectl set-time "' . $sysTime . '"');
    if (empty($out)) {
        return "success";
    }
    return "fail";
}

function setHardwareClock()
{
    // $out = shell_exec('cp /usr/share/zoneinfo/' . $out_zone . ' /etc/localtime');
    $out = shell_exec('hwclock -w');
    if (empty($out)) {
        return "success";
    }
    return "fail";
}
