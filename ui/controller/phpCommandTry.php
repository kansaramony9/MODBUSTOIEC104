<?php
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

function uploadPHPFile($sourceFileName, $destinationFileName, $targetDirectory)
{
    $targetPath = shell_exec("find " . $targetDirectory . " -name '" . $destinationFileName . "'");
    if (empty($targetPath)) {
        return "File does not exist";
    }

    // move_uploaded_file($sourceFileName,$targetDirectory.$out);
}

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

        $out = shell_exec("tar -xzf " . $importSettingsPath . $targetFile . " -C " . $targetDirectory);

        if (!empty($out)) {
            return "fail";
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
        echo $backupDirectoryPath . "\n";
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
// $file_to_search = "trial.php";

// echo "\n\n" . search_file('.', $file_to_search);

// echo importSettings(array());
// echo clearVariables();
//echo loadFactorySettings1();
// echo checkTarFile("/var/www/html/iec104_v2/");
//echo loadFactorySettings1();
echo shell_exec("eval echo ~$USER");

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
