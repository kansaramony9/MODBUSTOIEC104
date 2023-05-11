<?php
include_once "model/iecConfigModel.php";

define("TLS_UPLOAD_DIRECTORY", getcwd() . "/tls/");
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
        $command = $_POST['ctype'];
        $to = $_POST['t0'];
        $t1 = $_POST['t1'];
        $t2 = $_POST['t2'];
        $t3 = $_POST['t3'];
        $k = $_POST['k'];
        $w = $_POST['w'];
        $asdu = $_POST['asdu'];
        $p1 = $_POST['p1'];
        $penable = $_POST['penable'];
        $p2 = $_POST['p2'];
        $bgscan_enable = $_POST['bgscan_enable'];
        $timeout = $_POST['ctime'];
        $tlsEnable = intval($_POST['tls_enable']);
        if($tlsEnable){
            $tlsMinVersion = $_POST['tls_min_version'];
            $tlsOwnKeyFilename = $_FILES['tls_own_key_file']['name'];
            $tlsOwnCertFilename = $_FILES['tls_own_cert_file']['name'];
            $tlsCACertFilename = $_FILES['tls_ca_cert_file']['name'];
            $tlsAllowedCertFilename = $_FILES['tls_allowed_cert_file']['name'];
        }

        
        
        


        $deviceDetails = array('port' => $port, 'ip1' => $ip1, 'ip2' => $ip2, 'ip3' => $ip3, 'ip4' => $ip4, 'stime' => $time1, 'outtime' => $time2, 'ctype' => $command, 't0' => $to,
            't1' => $t1, 't2' => $t2, 't3' => $t3, 'k' => $k, 'w' => $w, 'asdu' => $asdu, 'p1' => $p1, 'penable' => $penable, 'p2' => $p2, 'bgscan_enable' => $bgscan_enable, 'ctime' => $timeout, 'tls_enable' => $tlsEnable);

        if($tlsEnable){
            $status = $this->checkTLSFileType();
            if(strcmp($status,"success") != 0 ){
                return $status;
            }

            $status = $this->uploadTLSFiles();
            if(strcmp($status,"success") != 0 ){
                return $status;
            }

            $deviceDetails['tls_min_version'] =$tlsMinVersion;

            if(!empty($tlsOwnKeyFilename)){
                $deviceDetails['tls_own_key_file'] = $tlsOwnKeyFilename;
            }

            if(!empty($tlsOwnCertFilename)){
                $deviceDetails['tls_own_cert_file'] = $tlsOwnCertFilename;
            }

            if(!empty( $tlsCACertFilename)){
                $deviceDetails['tls_ca_cert_file'] =  $tlsCACertFilename;
            }

            if(!empty($tlsAllowedCertFilename)){
                $deviceDetails['tls_allowed_cert_file'] = $tlsAllowedCertFilename;
            }
        }
        $status = $this->iecConfigModel->updateConfig($deviceDetails);

        return $status;
    }

    public function checkTLSFileType()
    {
        $tlsOwnKeyFilename = $_FILES['tls_own_key_file']['name'];
        $tlsOwnCertFilename = $_FILES['tls_own_cert_file']['name'];
        $tlsCACertFilename = $_FILES['tls_ca_cert_file']['name'];
        $tlsAllowedCertFilename = $_FILES['tls_allowed_cert_file']['name'];

        if(!empty($tlsOwnKeyFilename)){
            $file_extension = strtolower(pathinfo($tlsOwnKeyFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'pem') != 0){
                return "Wrong Own Key file uploaded! File with extension .pem expected.";
            }
        }

        if(!empty($tlsOwnCertFilename)){
            $file_extension = strtolower(pathinfo($tlsOwnCertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong Own Certificate file uploaded! File with extension .crt expected.";
            }
        }

        if(!empty($tlsCACertFilename)){

            $file_extension = strtolower(pathinfo($tlsCACertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong CA Certificate file uploaded! File with extension .crt expected.";
            }
        }

        if(!empty($tlsAllowedCertFilename)){

            $file_extension = strtolower(pathinfo($tlsAllowedCertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong Allowed Certificate file uploaded! File with extension .crt expected.";
            }
        }

        return "success";
    }

    public function uploadTLSFiles()
    {
        $tlsOwnKeyFilename = $_FILES['tls_own_key_file']['name'];
        $tlsOwnCertFilename = $_FILES['tls_own_cert_file']['name'];
        $tlsCACertFilename = $_FILES['tls_ca_cert_file']['name'];
        $tlsAllowedCertFilename = $_FILES['tls_allowed_cert_file']['name'];
        $targetDirectory = constant("TLS_UPLOAD_DIRECTORY");


        try {


            
            if (!empty($tlsOwnKeyFilename) && !move_uploaded_file($_FILES['tls_own_key_file']["tmp_name"], $targetDirectory . $tlsOwnKeyFilename)) {
                return "Error uploading " . $tlsOwnKeyFilename . " to path " . $targetDirectory;
            }

            if (!empty($tlsOwnCertFilename) && !move_uploaded_file($_FILES['tls_own_cert_file']["tmp_name"], $targetDirectory . $tlsOwnCertFilename)) {
                return "Error uploading " . $tlsOwnCertFilename . " to path " . $targetDirectory;
            }
            if (!empty($tlsCACertFilename) &&  !move_uploaded_file($_FILES['tls_ca_cert_file']["tmp_name"], $targetDirectory . $tlsCACertFilename)) {
                return "Error uploading " . $tlsCACertFilename . " to path " . $targetDirectory;
            }

            if (!empty($tlsAllowedCertFilename) && !move_uploaded_file($_FILES['tls_allowed_cert_file']["tmp_name"], $targetDirectory . $tlsAllowedCertFilename)) {
                return "Error uploading " . $tlsAllowedCertFilename . " to path " . $targetDirectory;
            }

            return "success";
    
        } catch (Exception $e) {
            return "Error uploading file."+$e;
        }
    }
}
