
<?php

$th1 = "<tr>
<th>Row id</th>
<th>Model Id</th>
<th>Model Modbus Id</th>
<th>Slave Id</th>
<th>Function Type</th>
<th>Data format</th>
<th>Start Address</th>
<th>Start Address Higher</th>
<th>Start Address Lower</th>
<th>No of Points.</th>
<th>Total Register.</th>
<th>CRC</th>
<th>CRC Higher</th>
<th>CRC Lower</th>
<th>Description</th>

</tr>";
$tr1 = '<tr>';
if (empty($deviceList)) {
    $tr1 = '';
}
foreach ($deviceList as $rowid => $r4) {

// $q6 = "select dtype from function_type where srno='" . $r4['fun'] . "'";
    // $re5 = $db->query($q6);
    // $r6 = $re5->fetchArray(SQLITE3_ASSOC);
    // $q9 = "select dtype from data_format where srno='" . $r4['data_format'] . "' ";
    // $re6 = $db->query($q9);
    // $r9 = $re6->fetchArray(SQLITE3_ASSOC);
    $tr1 .= '<td>' . $r4['rowid'] . '</td>
<td>' . $r4['model_details_id'] . '</td>
<td>' . $r4['model_modbus_id'] . '</td>
<td>' . $r4['sid'] . '</td>
<td>' . $functionTypeList[$r4['fun']] . '</td>
<td>' . $dataFormatList[$r4['data_format']] . '</td>
<td>' . $r4['sadd'] . '</td>
<td>' . $r4['sadd_H'] . '</td>
<td>' . $r4['sadd_L'] . '</td>
<td>' . $r4['points'] . '</td>
<td>' . $r4['len'] . '</td>
<td>' . $r4['crc'] . '</td>
<td>' . $r4['crc_H'] . '</td>
<td>' . $r4['crc_L'] . '</td>
<td>' . $r4['description'] . '</td>';
    $tr1 .= '</tr>';
}
$tblView = '<table id="modbusStrTable" class="table table-bordered table-striped" width="100%">
<thead>' . $th1 . '</thead>
<tbody>' . $tr1 . ' </tbody>
</table>';
