<?php
include_once "model/iecConfigModel.php";

class IECConfigController
{
    public $iecConfigModel;

    public function __construct()
    {
        $this->iecConfigModel = new IECConfigModel();
    }

    public function getConfigurationDetails()
    {
        return $this->iecConfigModel->getConfigurations();
    }

    public function updateConfigurationDetails()
    {
        $port = $_POST['port'];
        $ip1 = $_POST['ip1'];
        $ip2 = $_POST['ip2'];
        $ip3 = $_POST['ip3'];
        $ip4 = $_POST['ip4'];
        $time1 = $_POST['stime'];
        $time2 = $_POST['outtime'];
        // $command = $_POST['ctype'];
        
        $short_pulse = $_POST['short_pulse'];
        $long_pulse = $_POST['long_pulse'];
        $to = $_POST['t0'];
        $t1 = $_POST['t1'];
        $t2 = $_POST['t2'];
        $t3 = $_POST['t3'];
        $k = $_POST['k'];
        $w = $_POST['w'];
        $asdu = $_POST['asdu'];
        $p1 = $_POST['p1'];
        $penable = $_POST['penable'];
        $timeout = $_POST['ctime'];

        $deviceDetails = array('port' => $port, 'ip1' => $ip1, 'ip2' => $ip2, 'ip3' => $ip3, 'ip4' => $ip4, 'stime' => $time1, 'outtime' => $time2,  'short_pulse' => $short_pulse,'long_pulse' => $long_pulse,'t0' => $to,
            't1' => $t1, 't2' => $t2, 't3' => $t3, 'k' => $k, 'w' => $w, 'asdu' => $asdu, 'p1' => $p1, 'penable' => $penable, 'ctime' => $timeout);
        // $deviceDetails = array('port' => $port, 'ip1' => $ip1, 'ip2' => $ip2, 'ip3' => $ip3, 'ip4' => $ip4, 'stime' => $time1, 'outtime' => $time2, 'ctype' => $command, 't0' => $to,
        //     't1' => $t1, 't2' => $t2, 't3' => $t3, 'k' => $k, 'w' => $w, 'asdu' => $asdu, 'p1' => $p1, 'penable' => $penable, 'ctime' => $timeout);

        $status = $this->iecConfigModel->updateConfig($deviceDetails);

        return $status;
    }
}
