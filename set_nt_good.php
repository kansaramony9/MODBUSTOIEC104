<?php

function getRowIds()
{
    
    $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 'Select rowid from modbus_str'");

    // echo $output."\n";
    print_r(explode("\n",$output));
    $lines = explode("\n",$output);
    $rowidArr = [];
    foreach ($lines as $line) {   
        if(strlen($line)>0){
            $rowidArr[] = trim($line);
        }
    }
    return $rowidArr;
}


$rowids = getRowIds();

foreach ($rowids as $id) {
    $output = shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt$id.txt");
}

?>