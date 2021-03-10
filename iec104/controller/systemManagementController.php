<?php
define("CURRENT_DIRECTORY", getcwd() . "/");
define("HOME_USER_PATH", "/home/" . get_current_user() . "/");

//updating new port in xml file
function updatePortInDevicesummaryXML($newPort)
{
    $deviceDetails = simplexml_load_file("devicesummary.xml");
    $deviceDetails->port = $newPort;
    $deviceDetails->asXML("devicesummary.xml");
    return $deviceDetails->port;
}
//returns current port from xml
function getCurrentPort()
{
    $deviceDetails = simplexml_load_file("devicesummary.xml");
    $out = shell_exec("cat /etc/lighttpd.conf | grep server.port");
    $isServerPortLineCommented = strpos($out, "#");

    $currentSystemPort = "80";
    if ($isServerPortLineCommented === false) {
        $arr1 = explode('=', $out);
        $currentSystemPort = trim($arr1[1]);
    }

    if ($currentSystemPort !== $deviceDetails->port) {
        $port = updatePortInDevicesummaryXML($currentSystemPort);
    }
    return $currentSystemPort;
}

function updatePort($oldPort, $newPort)
{
    $a = "server.port = ";
    $old = $a . $oldPort;
    $new = $a . $newPort;
    $updatePortCommand = "sed -i 's/" . $old . "/" . $new . "/' /etc/lighttpd.conf";
    $result1 = shell_exec($updatePortCommand);

    if (!empty($result1)) {
        return "fail";
    }

    $restartLighttpdCommand = "systemctl restart lighttpd";
    $result2 = shell_exec($restartLighttpdCommand);

    // header('Location: http://'.$_SERVER["SERVER_ADDR"].':'.$oldPort.'/');

    return updatePortInDevicesummaryXML($newPort);
}

function uploadFirmware($file_array)
{
    $t = shell_exec('eval echo ~$USER') . "/";
    $targetFile = basename($file_array["name"]);
    $file_extension = strtolower(pathinfo($targetFile, PATHINFO_EXTENSION));
    // $targetDirectory = "/www/pages/iec104/";
    $targetDirectory = constant("CURRENT_DIRECTORY");
    $tmpUploadedFileName = $file_array["tmp_name"];
    $fileType = $file_array["type"];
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
            $result = uploadTxtFile($file_array, $targetDirectory . "data_text/");
            break;
        default:
            if ($fileType === "application/octet-stream") {
                $result = uploadOutFile($file_array, $homePath);

            } else {
                $result = "Wrong file type";
            }

    }
    return $result;
}
function uploadTarFile($tmpUploadedFileName, $filename, $targetDirectory)
{
    $result = "";
    $uploadPath = $targetDirectory . "my_upload/";
    $homePath = constant("HOME_USER_PATH");
    $uploadedTarFilePath = $uploadPath . $filename;

    shell_exec("rm -rf " . $uploadPath . "*");

    try {
        $out = shell_exec("tar -czf " . $uploadedTarFilePath . " /dev/null");
        if (!move_uploaded_file($tmpUploadedFileName, $uploadedTarFilePath)) {
            return "Firmware file was not found or uploaded.";
        }

        // decompress from gz
        $out = shell_exec("tar -xzf " . $uploadedTarFilePath . " -C " . $uploadPath);

        $pagesPath = trim(shell_exec("find " . $uploadPath . " -maxdepth 2 -name 'pages' | head -n 1"));

        if (!empty($pagesPath)) {

            $out = shell_exec("cp -r " . $pagesPath . " /www/");

            if (!empty($out)) {
                $result = "Error copying pages from " . $pagesPath . ". ";
            }
        }

        $rootPath = trim(shell_exec("find " . $uploadPath . "  -maxdepth 2 -name 'root' | head -n 1"));

        if (!empty($rootPath)) {

            $out = shell_exec('cp -r ' . $rootPath . ' /home/');

            if (!empty($out)) {
                $result .= "Error copying root from " . $rootPath . ". ";
            }
        }
        shell_exec("find " . $uploadPath . "  -maxdepth 1  ! -name '*.tar.gz' | tail -n +2 | xargs -r rm -rf {} \\");
        shell_exec('chmod 0777 ' . $homePath . '*');
        shell_exec('chmod 0777 ' . $homePath . 'data_text/*');
        shell_exec('chmod 0777 ' . $targetDirectory);
        shell_exec("chmod 0777 " . $targetDirectory . "db");
        shell_exec("chmod 0777 " . $targetDirectory . "db/*");
        if (empty($result)) {
            $result = "success";
        }
    } catch (Exception $e) {
        return "Error uploading tar files."+$e;
    }
    return $result;
}

function uploadPHPFile($sourceFileName, $destinationFileName, $targetDirectory)
{

    $targetPath = trim(shell_exec("find " . $targetDirectory . " -maxdepth 2 -name '" . $destinationFileName . "'  | head -n 1"));
    $result = "success";
    if (empty($targetPath)) {
        $targetPath = $targetDirectory . $destinationFileName;

    }
    if (!move_uploaded_file($sourceFileName, $targetPath)) {
        return "Error uploading " . $destinationFileName . " to " . $targetPath;
    }
    return $result;
}

function uploadTxtFile($file_array, $targetDirectory)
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
function uploadOutFile($file_array, $targetDirectory)
{
    try {
        //return implode("\n",$file_array);
        if (!move_uploaded_file($file_array["tmp_name"], $targetDirectory . $file_array["name"])) {
            return "Error uploading " . $file_array["name"] . " to path " . $targetDirectory;
        }

    } catch (Exception $e) {
        return "Error uploading file."+$e;
    }
    return 'success';
}

//checks directory , checks tar file and deletes if present
function checkTarFile($targetDirectory, $targetFile)
{

    if (!scandir($targetDirectory)) {
        // mkdir($targetDirectory);
        $out = shell_exec("mkdir " . $targetDirectory);
    }

    if (file_exists($targetDirectory . $targetFile)) {
        unlink($targetDirectory . $targetFile);
    }
    if (file_exists($targetDirectory . $targetFile . ".gz")) {
        unlink($targetDirectory . $targetFile . ".gz");
    }

    return true;
}

//returns list of all files path in tar archive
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
//exports device configuration and database as tar.gz
function exportSettings()
{
    try
    {

        $targetDirectory = constant("CURRENT_DIRECTORY");

        checkTarFile($targetDirectory . "export_settings/", "export.tar");
        // $files_exported = $targetDirectory . "db " . $targetDirectory . "devicesummary.xml";
        // $out = shell_exec("tar -cvzf export_settings/export_settings.tar.gz " . $files_exported);
        $out = shell_exec("tar -czf export_settings/export_settings.tar.gz db devicesummary.xml");
        if (!empty($out)) {
            return "false";
        }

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
        $targetFile = basename($file_array["name"]);
        $targetDirectory = constant("CURRENT_DIRECTORY");
        $tmpUploadedFileName = $file_array["tmp_name"];
        $importSettingsPath = $targetDirectory . "import_settings/";

        shell_exec("rm -rf " . $importSettingsPath . "*");

        shell_exec("tar -czf " . $importSettingsPath . $targetFile . " /dev/null");
        if (!move_uploaded_file($tmpUploadedFileName, $importSettingsPath . $targetFile)) {
            return "Uploaded file can't be found";
        }

        $out = shell_exec("tar -xzf " . $importSettingsPath . $targetFile . " -C " . $importSettingsPath);
        $dbPath = trim(shell_exec("find " . $importSettingsPath . " -maxdepth 2 -name 'db' | head -n 1"));
        if (!empty($dbPath)) {

            $out = shell_exec("cp -r " . $dbPath . " " . $targetDirectory);

        }

        $deviceSummPath = trim(shell_exec("find " . $importSettingsPath . " -maxdepth 2 -name 'devicesummary.xml' | head -n 1"));
        if (!empty($deviceSummPath)) {

            $out = shell_exec("cp -r " . $deviceSummPath . " " . $targetDirectory);

        }

        shell_exec("chmod 0777 " . $targetDirectory . "db");
        shell_exec("chmod 0777 " . $targetDirectory . "db/*");

        if (!empty($out)) {
            return "fail";
        }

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
        $targetDirectory = constant("CURRENT_DIRECTORY");
        $backupDirectoryPath = dirname($targetDirectory) . "/back_up/";

        //checks back_up folder is present or not
        if (!scandir($backupDirectoryPath)) {
            return "Back up folder can't be found";
        }

        if (!file_exists($backupDirectoryPath . $targetFile)) {
            throw new Exception("Back up archive doesn't exist at path " . $backupDirectoryPath . $targetFile);
        }

        //deleting .tar uncompressed file from .tar.gz to avoid overwriting error
        $tarFilename = explode(".gz", $targetFile);
        if (file_exists($backupDirectoryPath . $tarFilename[0])) {
            unlink($backupDirectoryPath . $tarFilename[0]);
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
