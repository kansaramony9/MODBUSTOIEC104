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
        // $asdu = $_POST['asdu'];
        $asdu = 1;
        $p1 = $_POST['p1'];
        $penable = $_POST['penable'];
        $p2 = $_POST['p2'];
        $bgscan_enable = $_POST['bgscan_enable'];
        $timeout = $_POST['ctime'];
        $to = $_POST['t0'];
        $t1 = $_POST['t1'];
        $t2 = $_POST['t2'];
        $t3 = $_POST['t3'];
        $k = $_POST['k'];
        $w = $_POST['w'];
        $cot_size = $_POST['cot_size'];
        $casdu_size = $_POST['common_asdu_size'];
        $ioa_size = $_POST['ioa_size'];
        $apduDataSize = $_POST['apdu_data_size'];
        $time1 = $_POST['stime'];
        $selectTimeout = $_POST['select_timeout'];
        $command = $_POST['ctype'];

        $deviceDetails = array('port' => $port, 'ip1' => $ip1, 'ip2' => $ip2, 'ip3' => $ip3, 'ip4' => $ip4, 'stime' => $time1, 'ctype' => $command, 't0' => $to,
            't1' => $t1, 't2' => $t2, 't3' => $t3, 'k' => $k, 'w' => $w, 'cot_size' => $cot_size, 'common_asdu_size' => $casdu_size, 'ioa_size' => $ioa_size,'apdu_data_size' => $apduDataSize, 'asdu' => $asdu, 'p1' => $p1, 'penable' => $penable, 'p2' => $p2, 'bgscan_enable' => $bgscan_enable, 'ctime' => $timeout,'select_timeout' => $selectTimeout);

        
        $status = $this->iecConfigModel->updateConfig($deviceDetails);

        return $status;
    }

    public function checkTLSFileType()
    {
        $tlsOwnKeyFilename = $_FILES['tls_own_key_file']['name'];
        $tlsOwnCertFilename = $_FILES['tls_own_cert_file']['name'];

        $tlsCA1CertFilename = $_FILES['tls_ca_1_cert_file']['name'];
        $tlsAllowed1CertFilename = $_FILES['tls_allowed_1_cert_file']['name'];

        $tlsCA2CertFilename = $_FILES['tls_ca_2_cert_file']['name'];
        $tlsAllowed2CertFilename = $_FILES['tls_allowed_2_cert_file']['name'];

        $tlsCA3CertFilename = $_FILES['tls_ca_3_cert_file']['name'];
        $tlsAllowed3CertFilename = $_FILES['tls_allowed_3_cert_file']['name'];

        $tlsCA4CertFilename = $_FILES['tls_ca_4_cert_file']['name'];
        $tlsAllowed4CertFilename = $_FILES['tls_allowed_4_cert_file']['name'];
       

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

        /* Master 1 Certificate checking file extension */
        if(!empty($tlsCA1CertFilename)){

            $file_extension = strtolower(pathinfo($tlsCA1CertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong CA Certificate file uploaded for Master 1! File with extension .crt expected.";
            }
        }

        if(!empty($tlsAllowed1CertFilename)){

            $file_extension = strtolower(pathinfo($tlsAllowed1CertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong Allowed Certificate file uploaded for Master 1! File with extension .crt expected.";
            }
        }

         /* Master 2 Certificate checking file extension */
         if(!empty($tlsCA2CertFilename)){

            $file_extension = strtolower(pathinfo($tlsCA2CertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong CA Certificate file uploaded for Master 2! File with extension .crt expected.";
            }
        }

        if(!empty($tlsAllowed2CertFilename)){

            $file_extension = strtolower(pathinfo($tlsAllowed2CertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong Allowed Certificate file uploaded for Master 2! File with extension .crt expected.";
            }
        }

          /* Master 3 Certificate checking file extension */
          if(!empty($tlsCA3CertFilename)){

            $file_extension = strtolower(pathinfo($tlsCA3CertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong CA Certificate file uploaded for Master 3! File with extension .crt expected.";
            }
        }

        if(!empty($tlsAllowed3CertFilename)){

            $file_extension = strtolower(pathinfo($tlsAllowed3CertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong Allowed Certificate file uploaded for Master 3! File with extension .crt expected.";
            }
        }
        
        /* Master 4 Certificate checking file extension */
        if(!empty($tlsCA4CertFilename)){

            $file_extension = strtolower(pathinfo($tlsCA4CertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong CA Certificate file uploaded for Master 4! File with extension .crt expected.";
            }
        }

        if(!empty($tlsAllowed4CertFilename)){

            $file_extension = strtolower(pathinfo($tlsAllowed4CertFilename, PATHINFO_EXTENSION));
            if(strcmp($file_extension,'crt') != 0){
                return "Wrong Allowed Certificate file uploaded for Master 4! File with extension .crt expected.";
            }
        }

        

        return "success";
    }

    public function uploadTLSFiles()
    {
        $tlsOwnKeyFilename = $_FILES['tls_own_key_file']['name'];
        $tlsOwnCertFilename = $_FILES['tls_own_cert_file']['name'];

        $tlsCA1CertFilename = $_FILES['tls_ca_1_cert_file']['name'];
        $tlsAllowed1CertFilename = $_FILES['tls_allowed_1_cert_file']['name'];

        $tlsCA2CertFilename = $_FILES['tls_ca_2_cert_file']['name'];
        $tlsAllowed2CertFilename = $_FILES['tls_allowed_2_cert_file']['name'];

        $tlsCA3CertFilename = $_FILES['tls_ca_3_cert_file']['name'];
        $tlsAllowed3CertFilename = $_FILES['tls_allowed_3_cert_file']['name'];

        $tlsCA4CertFilename = $_FILES['tls_ca_4_cert_file']['name'];
        $tlsAllowed4CertFilename = $_FILES['tls_allowed_4_cert_file']['name'];

        $targetDirectory = constant("TLS_UPLOAD_DIRECTORY");


        try {


            
            if (!empty($tlsOwnKeyFilename) && !move_uploaded_file($_FILES['tls_own_key_file']["tmp_name"], $targetDirectory . $tlsOwnKeyFilename)) {
                return "Error uploading " . $tlsOwnKeyFilename . " to path " . $targetDirectory;
            }

            if (!empty($tlsOwnCertFilename) && !move_uploaded_file($_FILES['tls_own_cert_file']["tmp_name"], $targetDirectory . $tlsOwnCertFilename)) {
                return "Error uploading " . $tlsOwnCertFilename . " to path " . $targetDirectory;
            }


            /* Uploading Master 1 CA and Allowed certficate */
            if (!empty($tlsCA1CertFilename) &&  !move_uploaded_file($_FILES['tls_ca_1_cert_file']["tmp_name"], $targetDirectory . $tlsCA1CertFilename)) {
                return "Error uploading " . $tlsCA1CertFilename . " to path " . $targetDirectory;
            }

            if (!empty($tlsAllowed1CertFilename) && !move_uploaded_file($_FILES['tls_allowed_1_cert_file']["tmp_name"], $targetDirectory . $tlsAllowed1CertFilename)) {
                return "Error uploading " . $tlsAllowed1CertFilename . " to path " . $targetDirectory;
            }

            /* Uploading Master 2 CA and Allowed certficate */
            if (!empty($tlsCA2CertFilename) &&  !move_uploaded_file($_FILES['tls_ca_2_cert_file']["tmp_name"], $targetDirectory . $tlsCA2CertFilename)) {
                return "Error uploading " . $tlsCA2CertFilename . " to path " . $targetDirectory;
            }

            if (!empty($tlsAllowed2CertFilename) && !move_uploaded_file($_FILES['tls_allowed_2_cert_file']["tmp_name"], $targetDirectory . $tlsAllowed2CertFilename)) {
                return "Error uploading " . $tlsAllowed2CertFilename . " to path " . $targetDirectory;
            }

            /* Uploading Master 3 CA and Allowed certficate */
            if (!empty($tlsCA3CertFilename) &&  !move_uploaded_file($_FILES['tls_ca_3_cert_file']["tmp_name"], $targetDirectory . $tlsCA3CertFilename)) {
                return "Error uploading " . $tlsCA3CertFilename . " to path " . $targetDirectory;
            }

            if (!empty($tlsAllowed3CertFilename) && !move_uploaded_file($_FILES['tls_allowed_3_cert_file']["tmp_name"], $targetDirectory . $tlsAllowed3CertFilename)) {
                return "Error uploading " . $tlsAllowed3CertFilename . " to path " . $targetDirectory;
            }

            /* Uploading Master 4 CA and Allowed certficate */
            if (!empty($tlsCA4CertFilename) &&  !move_uploaded_file($_FILES['tls_ca_4_cert_file']["tmp_name"], $targetDirectory . $tlsCA4CertFilename)) {
                return "Error uploading " . $tlsCA4CertFilename . " to path " . $targetDirectory;
            }

            if (!empty($tlsAllowed4CertFilename) && !move_uploaded_file($_FILES['tls_allowed_4_cert_file']["tmp_name"], $targetDirectory . $tlsAllowed4CertFilename)) {
                return "Error uploading " . $tlsAllowed4CertFilename . " to path " . $targetDirectory;
            }

            return "success";
    
        } catch (Exception $e) {
            return "Error uploading file."+$e;
        }
    }
}
