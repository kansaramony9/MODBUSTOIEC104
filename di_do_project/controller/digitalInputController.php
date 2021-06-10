<?php
// cat /sys/class/gpio/gpio107/value for reading status (1 means Off,0 means 0)

// $GPIO_NO = ['124' ,'133' ,'7' ,'120' ,'139' ,'8' ,'132' ,'63' ,'45' ,'126' ,'134' ,'138' ,'119' ,'125' ,'137' ,'136' ,'122' ,'116' ,'127' ,'117' ,'121' ,'123' ,'112' ,'115' ,'55' ,'50' ,'147' ,'175' ,'82' ,'51' ,'113' ,'114' ,'10' ,'56' ,'160' ,'53' ];
$GPIO_NO = ['124' ,'126' ,'133' ,'134' ,'7' ,'138' ,'120' ,'119' ,'139' ,'125' ,'8' ,'137' ,'132' ,'136' ,'63' ,'122' ,'45' ,'116' ,'127' ,'175' ,'117' ,'82' ,'121' ,'51' ,'123' ,'113' ,'112' ,'114' ,'115' ,'10' ,'55' ,'56' ,'50' ,'160' ,'147' ,'53' ];
// $GPIO_NO = ['124'];
function initializeDigitalInputs()
{
    $diList = [];
    $id = 0;
    
    foreach($GLOBALS['GPIO_NO'] as $gpioNo) {
        $gpio = 'gpio'.$gpioNo;
        $out = shell_exec('cat /sys/class/gpio/'.$gpio.'/value');
       
        if($out == 1){
            $status = 0;
        } else{
            $status = 1;
        }
        $diList[] = array('id' => ++$id,'gpio'=>$gpio,'status' => $status);
    }

    return $diList;
}
