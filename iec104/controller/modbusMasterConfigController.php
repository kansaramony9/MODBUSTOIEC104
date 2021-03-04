<?php
include_once "model/modbusMasterConfigModel.php";

class ModbusMasterConfigController
{
    public $modbusMasterConfigModel;

    public function __construct()
    {
        $this->modbusMasterConfigModel = new ModbusMasterConfigModel();
    }

    public function getConfigurationDetails()
    {
        $details = $this->modbusMasterConfigModel->getConfigurations();
        if ($details === "fail") {
            return null;
        }
        return $details;
    }

    public function updateConfigurationDetails()
    {

        $baudrate = $_POST['baudrate'];
        $databits = $_POST['databits'];
        $stopbits = $_POST['stopbits'];
        $parity = $_POST['parity'];

        $deviceDetails = array('baudrate' => $baudrate, 'databits' => $databits, 'stopbits' => $stopbits, 'parity' => $parity);

        $status = $this->modbusMasterConfigModel->updateConfig($deviceDetails);

        return $status;
    }
}
