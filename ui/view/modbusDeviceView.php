
<?php

$th1 = "<tr>
<th>Row id</th>
<th>Client id</th>
<th>Slave Address</th>
<th>Function Type</th>
<th>Description</th>
<th>Data format</th>
<th>Start Address</th>
<th>No of Points.</th>
<th>Value Lower Limit</th>
<th>Value Upper Limit</th>
<th>Connection Type</th>
<th>IP Settings(IP:Port)</th>
<th>Action</th>
</tr>";
$tr1 = '<tr>';
if (empty($deviceList)) {
    $tr1 = '';
}


foreach ($deviceList as $rowid => $r4) {


    $connTypeName = $connectionType[$r4['connection_type']];

    $ipPortStr = "-";


    if (count($r4["ipPortList"])) {
        $ipPortStr = "";
        foreach ($r4["ipPortList"] as $ipPort) {

            if ($ipPort['ip'] == '') {
                $ip = "-";
            } else {
                $ip = $ipPort['ip'];
            }
            if ($ipPort['port'] == '') {
                $port = "-";
            } else {
                $port = $ipPort['port'];
            }
            $ipPortStr .= $ip . " : " . $port . " <br/>";
        }
    }

    // $q6 = "select dtype from function_type where srno='" . $r4['fun'] . "'";
    // $re5 = $db->query($q6);
    // $r6 = $re5->fetchArray(SQLITE3_ASSOC);
    // $q9 = "select dtype from data_format where srno='" . $r4['data_format'] . "' ";
    // $re6 = $db->query($q9);
    // $r9 = $re6->fetchArray(SQLITE3_ASSOC);

    $tr1 .= '<td>' . $rowid . '</td>
<td>' . $r4['client_id'] . '</td>
<td>' . $r4['sid'] . '</td>
<td>' . $functionTypeList[$r4['fun']] . '</td>
<td>' . $r4['description'] . '</td>
<td>' . $dataFormatList[$r4['data_format']] . '</td>
<td>' . $r4['sadd'] . '</td>
<td>' . $r4['points'] . '</td>
<td>' . $r4['lower_limit'] . '</td>
<td>' . $r4['upper_limit'] . '</td>
<td>' . $connTypeName . '</td>
<td>' . $ipPortStr . '</td>
<td><a  title="Edit" data-toggle="modal" data-target="#modbusDeviceEditModal" data-keyboard="false" style="cursor: pointer" onclick="getModbusDeviceInfo(\'' . $r4['rowid'] . '\')" >
<i class="fa fa-edit"></i></a>
<a title="Delete"  style="cursor: pointer;"  id="deleteModbus"  onclick="deleteModbusDevice(\'' . $r4['rowid'] . '\')" >
<i class="fa fa-trash-o" ></i></a></td>';
    $tr1 .= '</tr>';
}
$tblView = '<table id="example1" class="table table-bordered table-striped" width="100%">
<thead>' . $th1 . '</thead>
<tbody>' . $tr1 . ' </tbody>
</table>';
