<?php
define("HOME_USER_PATH", "/home/" . get_current_user() . "/");

define("ETH_1_CONFIG_PATH", "eth0.yaml");
define("ETH_2_CONFIG_PATH", "eth1.yaml");

function isDHCPEnabled($configPath){
    $tt = "cat $configPath | grep 'dhcp4: yes' | cut -d ':' -f2";
    $tt = shell_exec("cat $configPath | grep 'dhcp4: yes' | cut -d ':' -f2");
    echo $tt."\n";
    $tt = shell_exec("date");
    sleep(1);
    $res = trim(shell_exec("cat $configPath | grep 'dhcp4: yes' | cut -d ':' -f2"));
    if(strpos($res,'yes') !== false){
        return true;
    }
    
    return false;
}

function getIPv4Details($configPath){
    $keyValPair = array();

    $ipAddress = "";
    $gateway = "";
    $netmask = "";
    $ipMethod = "dhcp";
    $dnsDetails = [];


    if(!isDHCPEnabled($configPath))
    {
        $ipMethod = "manual";
        $fp = fopen($configPath, "r");//open file in read mode  
        $contents = fread($fp, filesize($configPath));//read file   
        $lines = explode($contents,"\n");
        for ($i=0; $i < sizeof($lines) ; $i++) { 
            $line = $lines[$i];

            if(strpos($line,'addresses') !== false){
                $i++;
                $data1 = explode("/",explode("-",$line[$i])[1]);

                $ipaddress = trim($data1[0]);
                $netmask = trim($data1[1]);

                continue;
            }

            if(strpos($line,'gateway4') !== false){
                
                $data1 = explode(":",$line[$i]);

                $gateway = trim($data1[1]);
                
                continue;
            }

            if(strpos($line,'nameservers') !== false){
                $i++;

                $data1 = explode(",",rtrim(ltrim(explode(":",$line[$i])[1],"["),"]"));

                $dnsDetails[] = trim($data1[0]);
                $dnsDetails[] = trim($data1[1]);

                continue;
            }


        }

        fclose($fp);//close file 
    }

    $keyValPair['Address'] = $ipAddress;
    $keyValPair['Gateway'] = $gateway;
    $keyValPair['Method'] = $ipMethod;
    $keyValPair['Netmask'] = $netmask;
    $keyValPair['DNS'] = $dnsDetails;
}

/* Ethernet 1  */

function getEth1Details(){
    return getIPv4Details(ETH_1_CONFIG_PATH);
}

function updateEth1Details($POST){
    $ipMethod = $POST['ip'];
    if(strtolower($ipMethod) === "dhcp"){
        $execCommand = 'sed -n -i \'/ethernets/{p;:a;N;/macaddress/!ba;s/.*\n/    eth0:\n   dhcp4: yes\n/};p\' '.ETH_1_CONFIG_PATH;
    }else{

        $ipaddress = $POST['ipaddress'];
        $ipsubnetmask = ltrim($POST['ipsubnetmask'],"/");
        $defaultgateway = $POST['defaultgateway'];
        $dns1 = $POST['prednsaddress'];
        $dns2 = $POST['altdnsaddress'];
        
        $execCommand = 'sed -n -i \'/ethernets/{p;:a;N;/macaddress/!ba;s/.*\n/  eth0:\n   dhcp4: no\n   addresse:\n     - '.$ipaddress.'\/'.$ipsubnetmask.'\n   gateway4: '.$defaultgateway.'\n   nameservers:\n           addresses: ['.$dns1.','.$dns2.']\n/};p\' '.ETH_1_CONFIG_PATH;
    }
    shell_exec($execCommand);
    return "success";

}



/* Ethernet 1 Section Ends */

$POST = ["ip" => "manual", "ipaddress" => "172.16.16.251","ipsubnetmask" => "/24","defaultgateway" => "172.16.16.1",  "prednsaddress" => "8.8.8.8" , "altdnsaddress" => "1.1.1.1"];
print_r(updateEth1Details($POST));
return;
/* Ethernet 2  */

function getEth2Details(){
    return getIPv4Details(ETH_2_CONFIG_PATH);
}

function updateEth2Details(){
    $ipMethod = $_POST['ip'];
    if(strtolower($ipMethod) === "dhcp"){
        $execCommand = "sed -n -i '/ethernets/{p;:a;N;/macaddress/!ba;s/.*\n/    eth1:\n   dhcp4: yes\n/};p' ".ETH_2_CONFIG_PATH;
    }else{

       
        $ipaddress = $_POST['ipaddress'];
        $ipsubnetmask = $_POST['ipsubnetmask'];
        $defaultgateway = $_POST['defaultgateway'];
        $dns1 = $_POST['prednsaddress'];
        $dns2 = $_POST['altdnsaddress'];
        
        $execCommand = "sed -n -i '/ethernets/{p;:a;N;/macaddress/!ba;s/.*\n/  eth1:\n   dhcp4: no\n   addresse:\n     - $ipaddress\/$ipsubnetmask\n   gateway4: $defaultgateway\n   nameservers:\n           addresses: [$dns1,$dns2]\n/};p' ".ETH_2_CONFIG_PATH;
    }
    shell_exec($execCommand);
    return "success";

}
/* Ethernet 2 Section Ends */


function uptime()
{
    $uptime = shell_exec("uptime"); //returns  "11:34:52 up 18 days, 20:15,  1 user,  load average: 0.10, 0.14, 0.14"
    $arr = explode("up", explode(",", $uptime)[0]); //spliting to ["11:34:52 "," 18 days"] from "11:34:52 up 18 days, 20:15,  1 user,  load average: 0.10, 0.14, 0.14"
    $timeArr = explode(":", trim($arr[0])); // splitting time to [hr,min,sec]
    $uptimeString = trim($arr[1]) . ", " . $timeArr[0] . " hour, " . $timeArr[1] . " minutes, " . $timeArr[2] . " seconds"; //converting time to e.g. "3 days, 1 hour, 15 minutes, 48 seconds" this format
    echo $uptimeString;
}

function systemTime()
{
    return date("D, d M Y H:i:s "); //return time in e.g."Thu, 04 Feb 2021 06:48:45" this format
}

function getRam()
{
    $ram = shell_exec('free | grep Mem | awk \'{print $3/$2 * 100.0}\'');
    return $ram;
}

function getMemory()
{
    $memory = shell_exec('df -h | grep dev/root | cut -d \'G\' -f2 | cut -d \' \' -f1-5');
    return $memory;
}

function getCPUUsage()
{
    $out = shell_exec('top -n 1 -b | awk \'/^%Cpu/{print $2}\'');

    return $out;
}

function getDeviceDetails()
{
    $deviceDetails = simplexml_load_file("devicesummary.xml");
    return $deviceDetails;
}

function updateDeviceName($updatedName)
{
    $deviceDetails = simplexml_load_file("devicesummary.xml");

    $deviceDetails->devicename = $updatedName;
    $deviceDetails->asXML("devicesummary.xml");

    return $deviceDetails;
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
    // $out = shell_exec('cp /usr/share/zoneinfo/' . trim($out_zone). ' /etc/localtime');
    $out = shell_exec('timedatectl set-timezone ' . $out_zone);
    if (empty($out)) {
        return "success";
    }
    return "fail";
}

function getNTPStatus()
{
    $out = shell_exec('timedatectl | grep "Network time on"');
    $ntpStatus = trim(explode(":", trim($out))[1]);
    if ($ntpStatus === "yes") {
        return true;
    }
    return false;
}

function updateNTPStatus($ntpStatus)
{
    $out = shell_exec('timedatectl set-ntp ' . $ntpStatus);

    if (empty($out)) {
        return "success";
    }
    return "fail";
}

function updatePort($oldPort, $newPort)
{
    $a = "server.port = ";
    $old = $a . $oldPort;
    $new = $a . $newPort;

    $updatePortCommand = "sed -i '/" . $old . "/c " . $new . " ' /etc/lighttpd.conf";
    // $result1 = shell_exec($updatePortCommand);
    // if(!empty($result1)){
    //     return "fail";
    // }

    $restartLighttpdCommand = "systemctl restart lighttpd";
    // $result2 = shell_exec($restartLighttpdCommand);

    //updating new port in xml file
    $deviceDetails = simplexml_load_file("devicesummary.xml");
    $deviceDetails->port = $newPort;
    $deviceDetails->asXML("devicesummary.xml");

    return $deviceDetails->port;
}

function search_file($dir, $file_to_search)
{
    global $finalPath;
    $files = scandir($dir);

    foreach ($files as $key => $value) {

        $path = realpath($dir . DIRECTORY_SEPARATOR . $value);
        if (!is_dir($path)) {

            if ($file_to_search == $value) {
                echo "file found<br>";
                echo $path;
                $finalPath = $path;
                break;

            }

        } else if ($value != "." && $value != "..") {

            $finalPath = search_file($path, $file_to_search);

        }
    }
    return $finalPath;
}

// function uploadPHPFile($sourceFileName, $destinationFileName, $targetDirectory)
// {
//     $targetPath = shell_exec("find " . $targetDirectory . " -name '" . $destinationFileName . "'");
//     if (empty($targetPath)) {
//         return "File does not exist";
//     }

//     // move_uploaded_file($sourceFileName,$targetDirectory.$out);
// }

define("currentDirectory", getcwd() . "/");

function checkTarFile($targetDirectory, $targetFile)
{

    if (!scandir($targetDirectory)) {
        mkdir($targetDirectory);
    }

    if (file_exists($targetDirectory . $targetFile)) {
        echo "FOund export.tar\n";
        unlink($targetDirectory . $targetFile);
    }
    if (file_exists($targetDirectory . $targetFile . ".gz")) {
        echo "FOund export.tar.gz\n";

        unlink($targetDirectory . $targetFile . ".gz");
    }

    return true;
}
function addDirectoryToPhar($pharFile, $targetDirectory, $addDirectory)
{

    $files = scandir($targetDirectory);
    // $pFile = new PharData($pharFile);
    foreach ($files as $key => $value) {

        $path = realpath($targetDirectory . DIRECTORY_SEPARATOR . $value);
        // $pFile->getPath();
        if (!is_dir($path)) {

            $pharDestinationPath = $addDirectory . explode($addDirectory, $path)[1];

            $pharFile->addFile($path, $pharDestinationPath);
            // print_r(explode($targetDirectory, $path));

            // if($file_to_search == $value){
            //     echo "file found<br>";
            //     echo $path;
            //     break;
            // }

        } else if ($value != "." && $value != "..") {

            addDirectoryToPhar($pharFile, $path, $addDirectory);

        }
    }
}

function getAllArchiveFileList($archiveFilePhar)
{
    $file_list = array();

    foreach (new RecursiveIteratorIterator(new RecursiveDirectoryIterator($archiveFilePhar)) as $file) {
        $pathName = $file->getPathName();
        // echo "path:" . $pathName . " \nis directory " . is_dir($pathName) . "\n";

        //removes path ending with /. or /.. for e.g . db/root/.ssh/. || db/..
        if (!is_dir($pathName)) {
            array_push($file_list, $pathName);
        }

    }
    return $file_list;
}

//convert directory to tar archive

function clearVariables()
{
    $vars = array_keys(get_defined_vars());
    for ($i = 0; $i < sizeOf($vars); $i++) {
        echo $vars[$i] . "\n";
    }
    // unset($vars, $i);
}

function getModbusDataFromTxt()
{
    $rowid = "2";
    $contents = file_get_contents("/var/www/html/iec104_v2/db/root/" . $rowid . ".txt");
    echo $contents;
    return $contents;
}
function exportSettings1()
{
    try
    {
        $targetDirectory = constant("currentDirectory");

        checkTarFile($targetDirectory . "export_settings/", "export.tar");
        $files_exported = $targetDirectory . "db " . $targetDirectory . "devicesummary.xml";
        $out = shell_exec("tar -cvzf " . $targetDirectory . "export_settings/export_settings.tar.gz " . $files_exported);
        if (empty($out)) {
            return "false";
        }

    } catch (Exception $e) {
        return "Error while exporting settings." . $e->getMessage();
    }
    return "success";
}
function exportSettings()
{
    try
    {
        $targetDirectory = constant("currentDirectory");
        checkTarFile($targetDirectory . "export_settings/", "export.tar");

        $out = shell_exec("tar -czf export_settings/export_settings.tar.gz db devicesummary.xml");
        if (!empty($out)) {
            return "fail";
        }
        // //creates export.tar file in export_settings
        // $exportFile = new PharData($targetDirectory . "export_settings/export.tar");

        // //copies device configuration
        // $exportFile->addFile($targetDirectory . "devicesummary.xml", "devicesummary.xml");

        // //copies entire directory to archive file .1st arg = path of directory to be copied,2nd arg = base directory i.e. 1 directory parent to the directory to be copied in archive
        // $exportFile->buildFromIterator(new RecursiveIteratorIterator(new RecursiveDirectoryIterator($targetDirectory . "db")), dirname($targetDirectory) . "/" . basename($targetDirectory));
        // $exportFile->delete("db");
        // $exportFile->compress(Phar::GZ); //compressing to tar.gz
        // chmod($exportFile->getPath() . ".gz", 0777);

        // unlink($exportFile->getPath()); //deletes .tar and only tar.gz remains
    } catch (Exception $e) {
        return "Error while exporting settings." . $e->getMessage();
    }
    return "success";
}
//imports device configuration and database from tar.gz
function importSettings($file_array)
{
    try
    {

        // $targetFile = basename($file_array["name"]);
        // $targetDirectory = constant("currentDirectory");
        // $tmpUploadedFileName = $file_array["tmp_name"];
        // $importSettingsPath = $targetDirectory . "import_settings/";
        // if (!move_uploaded_file($tmpUploadedFileName, $importSettingsPath . $targetFile)) {
        //     return "Uploaded file can't be found";
        // }

        //------temp ----------------
        $targetFile = "export_settings.tar.gz";
        $targetDirectory = constant("currentDirectory");
        $importSettingsPath = $targetDirectory . "import_settings/";
        checkTarFile($importSettingsPath, explode(".gz", $targetFile)[0]);

        shell_exec('cp -r ' . $targetDirectory . "export_settings/" . $targetFile . ' ' . $importSettingsPath . $targetFile);

        // $out = shell_exec("tar -xzf " . $importSettingsPath . $targetFile . " -C ../trial_loadsettings/iec104");

        //------temp ends----------------

        $out = shell_exec("tar -xzf " . $importSettingsPath . $targetFile . " -C " . $importSettingsPath);
        $dbPath = trim(shell_exec("find " . $importSettingsPath . " -maxdepth 2 -name 'db' | head -n 1"));
        printMessage("dbPath" . $dbPath);
        if (!empty($dbPath)) {

            $out = shell_exec("cp -r " . $dbPath . " " . $targetDirectory);

        }

        $deviceSummPath = trim(shell_exec("find " . $importSettingsPath . " -maxdepth 2 -name 'devicesummary.xml' | head -n 1"));
        printMessage("deviceScdummPath" . $deviceSummPath);

        if (!empty($deviceSummPath)) {
            printMessage("cp -r " . $deviceSummPath . " " . $targetDirectory);

            $out = shell_exec("cp -r " . $deviceSummPath . " " . $targetDirectory);
        }

        shell_exec("chmod 0777 " . $targetDirectory . "db");
        shell_exec("chmod 0777 " . $targetDirectory . "db/*");
        // // decompress from gz
        // $importfileGZ = new PharData($importSettingsPath . $targetFile);
        // $importfileGZ->decompress(); // creates /path/to/my.tar

        // //unarchive from the tar
        // $importfile = new PharData($targetDirectory . "import_settings/" . explode(".gz", $targetFile)[0], Phar::KEY_AS_PATHNAME, null, Phar::TAR);
        // $file_list = getAllArchiveFileList($importfile);

        // $importfile->extractTo(rtrim($importSettingsPath, "/"), $file_list, true); //extracts files from directory
        // $importfile->extractTo(rtrim($importSettingsPath, "/"), "devicesummary.xml", true); //extracts single file

        // $out = shell_exec('cp -r ' . $importSettingsPath . 'db ' . $targetDirectory);
        // $out = shell_exec('cp -r ' . $importSettingsPath . 'devicesummary.xml ' . $targetDirectory);

        // unlink($importfileGZ->getPath()); //deletes tar.gz
        // unlink($importfile->getPath()); //deletes tar

    } catch (Exception $e) {
        return "Error while exporting settings." . $e->getMessage();
    }
    return "success";
}

function loadFactorySettings()
{
    try
    {

        $targetFile = "iec104_backup.tar.gz";
        $targetDirectory = constant("currentDirectory");
        $backupDirectoryPath = $targetDirectory . "back_up/";

        //checks back_up folder is present or not
        if (!scandir($backupDirectoryPath)) {
            return "Back up folder can't be found";
        }

        //deleting .tar uncompressed file from .tar.gz to avoid overwriting error
        if (file_exists($backupDirectoryPath . explode(".gz", $targetFile)[0])) {
            unlink($backupDirectoryPath . explode(".gz", $targetFile)[0]);
        }
        echo "tar -xzf " . $backupDirectoryPath . $targetFile . " -C " . dirname($targetDirectory);
        echo "\n";
        $out = shell_exec("tar -xzf " . $backupDirectoryPath . $targetFile . " -C " . dirname($targetDirectory));

        // $out = shell_exec("tar -xzf " . $backupDirectoryPath . $targetFile . " -C ../trial_loadsettings");

        // $out = shell_exec("tar -xzf " . $backupDirectoryPath . $targetFile . " -C " . $targetDirectory);
        if (!empty($out)) {
            return "fail";
        }
        shell_exec("chmod 0777 " . $targetDirectory . "db");
        shell_exec("chmod 0777 " . $targetDirectory . "db/*");
        // // decompress from gz
        // $backupGZ = new PharData($backupDirectoryPath . $targetFile);
        // $backupGZ->decompress(); // creates /path/to/my.tar

        // //unarchive from the tar
        // $backup = new PharData($backupDirectoryPath . explode(".gz", $targetFile)[0], Phar::KEY_AS_PATHNAME, null, Phar::TAR);

        // $backup->extractTo(dirname($targetDirectory), null, true); //extracts files to  directory

        // shell_exec("chmod 0777 " . $targetDirectory . "db");
        // shell_exec("chmod 0777 " . $targetDirectory . "db/*");

        // unlink($backup->getPath()); //deletes tar

    } catch (Exception $e) {
        return "Error while loading factory settings." . $e->getMessage();
    }
    return "success";
}
function loadFactorySettings1()
{
    try
    {
        $targetFile = "iec104_backup.tar.gz";
        $targetDirectory = constant("currentDirectory");
        $backupDirectoryPath = dirname($targetDirectory) . "/back_up/";

        //checks back_up folder is present or not
        if (!scandir($backupDirectoryPath)) {
            return "Back up folder can't be found";
        }

        //deleting .tar uncompressed file from .tar.gz to avoid overwriting error
        if (file_exists($backupDirectoryPath . explode(".gz", $targetFile)[0])) {
            unlink($backupDirectoryPath . explode(".gz", $targetFile)[0]);
        }

        $out = shell_exec("tar -xzf " . $backupDirectoryPath . $targetFile . " -C " . dirname($targetDirectory));
        if (!empty($out)) {
            return "fail";
        }

        shell_exec("chmod 0777 " . $targetDirectory . "db");
        shell_exec("chmod 0777 " . $targetDirectory . "db/*");
        shell_exec("chmod 0755 " . $targetDirectory . "controller/*");

    } catch (Exception $e) {
        return "Error while loading factory settings." . $e->getMessage();
    }
    return "success";
}

function printMessage($msg)
{
    echo $msg . "\n\n";
}
define("CURRENT_DIRECTORY", "/var/www/html/iec104/");

/* Update Firmware */
function uploadFirmware($file_array)
{
    $targetFile = basename($file_array["name"]);
    $file_extension = strtolower(pathinfo($targetFile, PATHINFO_EXTENSION));
    // $targetDirectory = "/var/www/html/iec104/";
    $targetDirectory = constant("CURRENT_DIRECTORY");
    $tmpUploadedFileName = $file_array["tmp_name"];
    $homePath = constant("HOME_USER_PATH");
    if (!scandir($targetDirectory . "my_upload")) {

        $out = shell_exec("mkdir " . $targetDirectory . "my_upload");
    }
    switch ($file_extension) {
        case "gz":
            $result = uploadTarFile($tmpUploadedFileName, $targetFile, $targetDirectory);
            break;
        case "php":
            $result = uploadPHPFile($tmpUploadedFileName, $targetFile, $targetDirectory); //move_uploaded_file($file_array["tmp_name"], $targetDirectory);
            break;
        case "txt":
            $result = uploadTxtFile($file_array, $homePath . "data_text/");
            break;
        default:
            $result = uploadOutFile($file_array, $homePath);
    }
    return $result;
}

function uploadTarFile($tmpUploadedFileName, $filename, $targetDirectory)
{
    $result = "";
    $uploadPath = $targetDirectory . "my_upload/";
    $homePath = constant("HOME_USER_PATH");
    $uploadedTarFilePath = $uploadPath . $filename;
    try {

        // $out = shell_exec("tar -czf " . $uploadedTarFilePath . " /dev/null");
        //  if (!move_uploaded_file($tmpUploadedFileName, $uploadedTarFilePath)) {
        //     return "Firmware file was not found or uploaded.";
        // }

        // decompress from gz
        printMessage("uploadedTarFilePath :: " . $uploadedTarFilePath);

        $out = shell_exec("tar -xzf " . $uploadedTarFilePath . " -C " . $uploadPath);

        printMessage("out afer extracting updatefirmware :: " . $out);

        $pagesPath = trim(shell_exec("find " . $uploadPath . " -name 'pages'"));
        printMessage("pagesPath ::  " . $pagesPath);

        if (!empty($pagesPath)) {
            printMessage("executing  'cp -r " . $pagesPath . " /www/'");

            $out = shell_exec("cp -r " . $pagesPath . " /www/");
            printMessage("out for 'cp -r " . $pagesPath . " /www/ ' after copying 'pages' folder " . $out);

            if (!empty($out)) {
                $result = "Error copying pages from " . $pagesPath . ". ";
            }
        }

        $rootPath = trim(shell_exec("find " . $uploadPath . " -maxdepth 3 -name 'root'"));
        printMessage("rootPath ::  " . $rootPath);

        if (!empty($rootPath)) {
            printMessage("executing  'cp -r " . $rootPath . " /home/");

            $out = shell_exec('cp -r ' . $rootPath . ' /home/');
            printMessage("out after copying home/root/ ::  " . $out);

            if (!empty($out)) {
                $result .= "Error copying root from " . $rootPath . ". ";
            }
        }

        shell_exec('chmod 0777 ' . $homePath . '*');
        shell_exec('chmod 0777 ' . $homePath . 'data_text/*');
        shell_exec('chmod 0777 ' . $targetDirectory);
        shell_exec("chmod 0777 " . $targetDirectory . "db");
        shell_exec("chmod 0777 " . $targetDirectory . "db/*");

    } catch (Exception $e) {
        return "Error uploading tar files."+$e;
    }
    return $result;
}
function uploadTarFile1($tmpUploadedFileName, $filename, $targetDirectory)
{
    $result = "";
    $uploadPath = $targetDirectory . "my_upload/";
    $homePath = constant("HOME_USER_PATH");
    $uploadedTarFilePath = $uploadPath . $filename;
    try {

        $out = shell_exec("tar -czf " . $uploadedTarFilePath . " /dev/null");
        if (!move_uploaded_file($tmpUploadedFileName, $uploadedTarFilePath)) {
            return "Firmware file was not found or uploaded.";
        }

        // decompress from gz
        $out = shell_exec("tar -xzf " . $uploadedTarFilePath . " -C " . $uploadPath);

        $pagesPath = trim(shell_exec("find " . $uploadPath . " -name 'pages'"));

        if (!empty($pagesPath)) {

            $out = shell_exec("cp -r " . $pagesPath . " /www/");

            if (!empty($out)) {
                $result = "Error copying pages from " . $pagesPath . ". ";
            }
        }

        $rootPath = trim(shell_exec("find " . $uploadPath . " -maxdepth 3 -name 'root'"));

        if (!empty($rootPath)) {

            $out = shell_exec('cp -r ' . $rootPath . ' /home/');

            if (!empty($out)) {
                $result .= "Error copying root from " . $rootPath . ". ";
            }
        }

        shell_exec('chmod 0777 ' . $homePath . '*');
        shell_exec('chmod 0777 ' . $homePath . 'data_text/*');
        shell_exec('chmod 0777 ' . $targetDirectory);
        shell_exec("chmod 0777 " . $targetDirectory . "db");
        shell_exec("chmod 0777 " . $targetDirectory . "db/*");

    } catch (Exception $e) {
        return "Error uploading tar files."+$e;
    }
    return $result;
}

function uploadPHPFile($sourceFileName, $destinationFileName, $targetDirectory)
{
    $targetPath = trim(shell_exec("find " . $targetDirectory . " -maxdepth 2 -name '" . $destinationFileName . "'"));
    $result = "success";
    if (!file_exists($targetPath)) {
        $result = $destinationFileName . " does not exist.";
    }
    if (!move_uploaded_file($sourceFileName, $targetPath)) {
        return "Error uploading " . $destinationFileName . " to " . $targetPath;
    }
    return $result;
}

function uploadTxtFile($file_array, $targetDirectory)
{
    try {
        // printMessage("cp ".$file_array["tmp_name"]." ".$targetDirectory.$file_array["name"]);
        // shell_exec("cp ".$file_array["tmp_name"]." ".$targetDirectory.$file_array["name"]);
        // if (!move_uploaded_file($file_array["tmp_name"], $targetDirectory . $file_array["name"])) {
        //     return "Error uploading " . $file_array["name"] . " to path " . $targetDirectory;
        // }

        shell_exec('chmod 0777 ' . $targetDirectory . '/*');

    } catch (Exception $e) {
        return "Error uploading file."+$e;
    }
    return 'success';
}

function uploadOutFile($file_array, $targetDirectory)
{
    try {
        if (!move_uploaded_file($file_array["tmp_name"], $targetDirectory . $file_array["name"])) {
            return "Error uploading " . $file_array["name"] . " to path " . $targetDirectory;
        }

        shell_exec('chmod 0777 ' . $targetDirectory . '/*');

    } catch (Exception $e) {
        return "Error uploading file."+$e;
    }
    return 'success';
}
/* Update Firmware ends here */

function removeAllFilesFromBackup()
{
    $cdir = dirname(constant("currentDirectory")) . "/";
    $backupPath = $cdir . "back_up/";
    $uploaddirPath = $backupPath . "upload/";

    printMessage("rm -r " . $backupPath . "iec104/* ");
    $out = shell_exec("rm -r " . $backupPath . "iec104/* ");

    printMessage("cd " . $backupPath . " && rm -r iec104_backup.tar.gz export_settings.tar.gz update_firmware.tar.gz");
    $out = shell_exec("cd " . $backupPath . " && rm -r iec104_backup.tar.gz export_settings.tar.gz update_firmware.tar.gz");

    printMessage("cd " . $uploaddirPath . "pages && rm -r iec104/* back_up/*");
    $out = shell_exec("cd " . $uploaddirPath . "pages && rm -r iec104/* back_up/*");

}
function runProg()
{

    $pathForRSA = '/home/hp_digi_server/.ssh/id_rsa';
    $cdir = dirname(dirname(constant("currentDirectory"))) . "/";
    $backupPath = $cdir . "back_up/";
    $uploaddirPath = $backupPath . "upload/";

    removeAllFilesFromBackup();

    printMessage("rm -r " . $backupPath . "iec104/* ");
    $out = shell_exec("rm -r " . $backupPath . "iec104/* ");

    printMessage("cd " . $backupPath . " && rm -r iec104_backup.tar.gz export_settings.tar.gz update_firmware.tar.gz");
    $out = shell_exec("cd " . $backupPath . " && rm -r iec104_backup.tar.gz export_settings.tar.gz update_firmware.tar.gz");

    printMessage("cd " . $uploaddirPath . "pages && rm -r iec104/* back_up/*");
    $out = shell_exec("cd " . $uploaddirPath . "pages && rm -r iec104/* back_up/*");

    //return remove after removes all files corectly

    printMessage("rsync -a --exclude={.vscode,.eslintrc,.prettierrc,*.tar.gz,phpCommandtry.php} " . $cdir . "iec104_v2/iec104/* " . $backupPath . "iec104/");
    $out = shell_exec("rsync -a --exclude={.vscode,.eslintrc,.prettierrc,*.tar.gz,phpCommandtry.php} " . $cdir . "iec104_v2/iec104/* " . $backupPath . "iec104/");
    printMessage($out);

    printMessage("rsync -a --exclude={.vscode,.eslintrc,.prettierrc,phpCommandtry.php} " . $cdir . "iec104_v2/iec104/* " . $uploaddirPath . "pages/iec104/");
    $out = shell_exec("rsync -a --exclude={.vscode,.eslintrc,.prettierrc,phpCommandtry.php} " . $cdir . "iec104_v2/iec104/* " . $uploaddirPath . "pages/iec104/");
    printMessage($out);

    printMessage("rsync -a " . $cdir . "iec104_v2/c_code/* " . $uploaddirPath . "root/");
    $out = shell_exec("rsync -a " . $cdir . "iec104_v2/c_code/* " . $uploaddirPath . "root/");
    printMessage($out);
    // printMessage("tar -czf " . $backupPath . "iec104_backup.tar.gz " . $backupPath . "iec104");
    // $out = shell_exec("tar -czf " . $backupPath . "iec104_backup.tar.gz " . $backupPath . "iec104");
    // printMessage($out);

    //iec104 backup
    printMessage("cd ../../back_up/  && tar -czvf iec104_backup.tar.gz iec104");
    $out = shell_exec("cd ../../back_up/  && tar -czvf iec104_backup.tar.gz iec104");
    printMessage($out);

    printMessage("rsync -a " . $backupPath . "iec104_backup.tar.gz " . $uploaddirPath . "pages/back_up/");
    $out = shell_exec("rsync -a " . $backupPath . "iec104_backup.tar.gz " . $uploaddirPath . "pages/back_up/");

    //updatefirmware tar creation
    printMessage("cd ../../back_up/  && tar -czvf update_firmware.tar.gz upload");
    $out = shell_exec("cd ../../back_up/  && tar -czvf update_firmware.tar.gz upload");
    printMessage($out);

    printMessage("tar -czvf " . $backupPath . "export_settings.tar.gz db devicesummary.xml");
    shell_exec("tar -czvf " . $backupPath . "export_settings.tar.gz db devicesummary.xml");

    //copy iec104 from local to remote connection
    $out = shell_exec('scp -c aes256-ctr -r * root@172.16.16.182:/var/www/html/iec104/');
    printMessage($out);

    //copy backup from local to remote connection

    $out = shell_exec("scp -c aes256-ctr -r ../../back_up/iec104_backup.tar.gz root@172.16.16.182:/var/www/html/back_up/ ");
    printMessage($out);
}

function copyToDevices($ip)
{
    $pathForRSA = '/home/hp_digi_server/.ssh/id_rsa';
    $cdir = dirname(constant("currentDirectory")) . "/";
    $backupPath = $cdir . "back_up/";
    $uploaddirPath = $backupPath . "upload/";

    //iec104 backup
    // printMessage("cd ../back_up/  && tar -czvf iec104_backup.tar.gz iec104");
    // $out = shell_exec("cd ../back_up/  && tar -czvf iec104_backup.tar.gz iec104");
    // printMessage($out);

    // printMessage("scp -c aes256-ctr -r ../back_up/iec104/* root@" . $ip . ":/var/www/html/iec104/");
    // shell_exec("scp -c aes256-ctr -r ../back_up/iec104/* root@" . $ip . ":/var/www/html/iec104/");

    // printMessage("scp -c aes256-ctr -r ../../back_up/iec104_backup.tar.gz  root@" . $ip . ":/var/www/html/back_up/");
    // shell_exec("scp -c aes256-ctr -r ../../back_up/iec104_backup.tar.gz  root@" . $ip . ":/var/www/html/back_up/");

    // printMessage("scp -c aes256-ctr -r /var/www/html/iec104_v2/assets/js/trafficMonitor.js root@" . $ip . ":/var/www/html/iec104/assets/js/");
    // shell_exec("scp -c aes256-ctr -r /var/www/html/iec104_v2/assets/js/trafficMonitor.js root@" . $ip . ":/var/www/html/iec104/assets/js/");

    printMessage("scp -c aes256-ctr -r /var/www/html/iec104_v2/iec104/assets/js/profile.js root@" . $ip . ":/var/www/html/iec104/assets/js/");
    shell_exec("scp -c aes256-ctr -r /var/www/html/iec104_v2/iec104/assets/js/profile.js root@" . $ip . ":/var/www/html/iec104/assets/js/");

    // $out = shell_exec("scp -c aes256-ctr -r ../back_up/iec104_backup.tar.gz root@" . $ip . ":/var/www/html/back_up/ ");
    // printMessage($out);
}
runProg();
//copyToDevices("172.16.16.182");

// copyToDevices("192.168.101.10");
// copyToDevices("192.168.102.10");
// copyToDevices("192.168.103.10");
// copyToDevices("192.168.104.10");
// copyToDevices("192.168.105.10");
// copyToDevices("192.168.106.10");

//echo uploadFirmware(array("name" => "update_firmware.tar.gz","tmp_name" => ""));
//echo uploadTxtFile(array("name" => "dcesummary.xml","tmp_name" =>"/var/www/html/iec104/devicesummary.xml"),"/home/root/data_text/");
//echo shell_exec("cp -r /var/www/html/iec104/my_upload/upload/pages /www/");

//runProg();

// $file_to_search = "trial.php";

// echo "\n\n" . search_file('.', $file_to_search);

//echo importSettings(array());
// echo clearVariables();
//echo exportSettings1();
// echo checkTarFile("/var/www/html/iec104_v2/");
//echo loadFactorySettings1();
// define("HOME_USER_PAT", "home/" . get_current_user() . "/");

/* some php functions are not working like Phar is not supported in php-cgi so commenting if want to use in future
function exportSettings()
{
try
{
$targetDirectory = constant("currentDirectory");
checkTarFile($targetDirectory . "export_settings/", "export.tar");
//creates export.tar file in export_settings
$exportFile = new PharData($targetDirectory . "export_settings/export.tar");

//copies device configuration
$exportFile->addFile($targetDirectory . "devicesummary.xml", "devicesummary.xml");

//copies entire directory to archive file .1st arg = path of directory to be copied,2nd arg = base directory i.e. 1 directory parent to the directory to be copied in archive
$exportFile->buildFromIterator(new RecursiveIteratorIterator(new RecursiveDirectoryIterator($targetDirectory . "db")), dirname($targetDirectory) . "/" . basename($targetDirectory));
$exportFile->delete("db");
$exportFile->compress(Phar::GZ); //compressing to tar.gz
chmod($exportFile->getPath() . ".gz", 0777);

unlink($exportFile->getPath()); //deletes .tar and only tar.gz remains
} catch (Exception $e) {
return "Error while exporting settings." . $e;
}
return "success";
}
function importSettings($file_array)
{
try
{

$targetFile = "export.tar.gz";
$file_extension = strtolower(pathinfo($targetFile, PATHINFO_EXTENSION));
// $targetDirectory = "/var/www/html/iec104/";
$targetDirectory = constant("currentDirectory");
$importSettingsPath = $targetDirectory . "import_settings/";

checkTarFile($importSettingsPath, explode(".gz", $targetFile)[0]);

//copies
shell_exec('cp -r ' . $targetDirectory . "export_settings/" . $targetFile . ' ' . $importSettingsPath . $targetFile);

// decompress from gz
$importfileGZ = new PharData($importSettingsPath . $targetFile);
$importfileGZ->decompress(); // creates /path/to/my.tar

//unarchive from the tar
$importfile = new PharData($targetDirectory . "import_settings/" . explode(".gz", $targetFile)[0], Phar::KEY_AS_PATHNAME, null, Phar::TAR);
$file_list = getAllArchiveFileList($importfile);

$importfile->extractTo(rtrim($importSettingsPath, "/"), $file_list, true); //extracts files from directory
$importfile->extractTo(rtrim($importSettingsPath, "/"), "devicesummary.xml", true); //extracts single file

$out = shell_exec('cp -r ' . $importSettingsPath . 'db ' . $targetDirectory);
$out = shell_exec('cp -r ' . $importSettingsPath . 'devicesummary.xml ' . $targetDirectory);

unlink($importfileGZ->getPath()); //deletes tar.gz
unlink($importfile->getPath()); //deletes tar
// $vars = array_keys(get_defined_vars());
// for ($i = 0; $i < sizeOf($vars); $i++) {
//     unset($vars[$i]);
// }
// unset($vars, $i);
clearVariables();
} catch (Exception $e) {
return "Error while importing settings::" . $e;
}

return "success";
}
function loadFactorySettings()
{
try
{

$targetFile = "iec104_backup.tar.gz";
$targetDirectory = constant("currentDirectory");
$backupDirectoryPath = $targetDirectory . "back_up/";

//checks back_up folder is present or not
if (!scandir($backupDirectoryPath)) {
return "Back up folder can't be found";
}

//deleting .tar uncompressed file from .tar.gz to avoid overwriting error
if (file_exists($backupDirectoryPath . explode(".gz", $targetFile)[0])) {
unlink($backupDirectoryPath . explode(".gz", $targetFile)[0]);
}

// decompress from gz
$backupGZ = new PharData($backupDirectoryPath . $targetFile);
$backupGZ->decompress(); // creates /path/to/my.tar

//unarchive from the tar
$backup = new PharData($backupDirectoryPath . explode(".gz", $targetFile)[0]);
// $file_list = getAllArchiveFileList($backup);

$backup->extractTo(dirname($targetDirectory), null, true); //extracts files to  directory

shell_exec("chmod 0777 " . $targetDirectory . "db");
shell_exec("chmod 0777 " . $targetDirectory . "db/*");

unlink($backup->getPath()); //deletes tar

} catch (Exception $e) {
return "Error while loading factory settings." . $e->getMessage();
}
return "success";
}
 */
