<?php
// cat /sys/class/gpio/gpio107/value for reading status (1 means Off,0 means 0)

$GPIO_NO = ['124' ,'133' ,'7' ,'120' ,'139' ,'8' ,'132' ,'63' ,'45' ,'126' ,'134' ,'138' ,'119' ,'125' ,'137' ,'136' ,'122' ,'116' ,'127' ,'117' ,'121' ,'123' ,'112' ,'115' ,'55' ,'50' ,'147' ,'175' ,'82' ,'51' ,'113' ,'114' ,'10' ,'56' ,'160' ,'53' ];
function initializeDigitalInputs()
{
    $diList = [];
    $id = 0;
    foreach($GLOBALS['GPIO_NO'] as $gpioNo) {
        $gpio = 'gpio'.$gpioNo;
        $out = shell_exec('cat /sys/class/gpio/'.$gpio.'/value');
        // $out = '1';

        // if (empty($out)) {
        //     $status = 'N.A.';
        //     $diList[] = array('id' => ++$id,'gpio'=>$gpio,'status' => $status);
        //     continue;
        // }

        if($out === '1'){
            $status = "0";
        } else{
            $status = "1";
        }
        $diList[] = array('id' => ++$id,'gpio'=>$gpio,'status' => $status);
    }

    return $diList;
}
