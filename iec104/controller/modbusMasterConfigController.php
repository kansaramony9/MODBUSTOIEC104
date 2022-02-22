<?php
include_once "model/modbusMasterRTUConfigModel.php";
include_once "model/modbusMasterTCPConfigModel.php";

class ModbusMasterConfigController
{
    public $modbusMasterRTUConfigModel;
    public $modbusMasterTCPConfigModel;

    public function __construct()
    {
        $this->modbusMasterRTUConfigModel = new ModbusMasterRTUConfigModel();
        $this->modbusMasterTCPConfigModel = new ModbusMasterTCPConfigModel();
    }

    public function getConfigurationDetails()
    {
        $details = $this->modbusMasterRTUConfigModel->getConfigurations();
        if ($details === "fail") {
            return null;
        }
        $details = array_merge($details, $this->modbusMasterTCPConfigModel->getConfigurations());
        return $details;
    }

    public function updateRTUConfigurationDetails()
    {

        $baudrate = $_POST['baudrate'];
        $databits = $_POST['databits'];
        $stopbits = $_POST['stopbits'];
        $parity = $_POST['parity'];

        $deviceDetails = array('baudrate' => $baudrate, 'databits' => $databits, 'stopbits' => $stopbits, 'parity' => $parity);

        $status = $this->modbusMasterRTUConfigModel->updateConfig($deviceDetails);

        return $status;
    }

    public function updateTCPConfigurationDetails()
    {

        $ip = $_POST['ip'];
        $port = $_POST['port'];

        $deviceDetails = array('ip' => $ip, 'port' => $port);

        $status = $this->modbusMasterTCPConfigModel->updateConfig($deviceDetails);

        return $status;
    }
}
