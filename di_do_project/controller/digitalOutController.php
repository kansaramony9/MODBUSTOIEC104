<?php

//echo 1 > /sys/class/gpio/gpio23/value for toggling

function toggleGPIO($gpio,$status)
{
    $out = shell_exec('echo '.$status.' > /sys/class/gpio/'.$gpio.'/value'); //writes '1' for on and '0' for off

    if (empty($out)) {
        return "success";
    }
    return "fail";
}

function toggleAllGPIO($gpios,$status){

    foreach($gpios as $gpioNo){
        toggleGPIO('gpio'.$gpioNo,(int)$status);
    }
}




