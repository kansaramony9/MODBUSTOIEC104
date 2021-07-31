
<?php

$th1 = "<tr>
<th>Id</th>
<th>Model Name</th>
<th>Slave Id</th>
<th>Action</th>
</tr>";
$tr1 = '<tr>';

$i = 0;
if (empty($list)) {
    $tr1 = '';
}
foreach ($list as $rowid => $r4) {

// $q6 = "select dtype from function_type where srno='" . $r4['fun'] . "'";
    // $re5 = $db->query($q6);
    // $r6 = $re5->fetchArray(SQLITE3_ASSOC);
    // $q9 = "select dtype from data_format where srno='" . $r4['data_format'] . "' ";
    // $re6 = $db->query($q9);
    // $r9 = $re6->fetchArray(SQLITE3_ASSOC);
    $tr1 .= '<td>' . ++$i . '</td>
<td>' . $r4['name'] . '</td>
<td>' . $r4['sid'] . '</td>
<td><a  title="Edit" data-toggle="modal" data-target="#modelSlaveEditModal" data-keyboard="false" style="cursor: pointer" onclick="getModelSlaveInfo(\'' . $r4['id'] . '\')" >
<i class="fa fa-edit"></i></a>
<a title="Delete"  style="cursor: pointer;"  id="deleteModelSlave"  onclick="deleteModelSlave(\'' . $r4['sid'] . '\')" >
<i class="fa fa-trash-o" ></i></a></td>';
    $tr1 .= '</tr>';
}
$tblView = '<table id="modelSlaveTable" class="table table-bordered table-striped" width="100%">
<thead>' . $th1 . '</thead>
<tbody>' . $tr1 . ' </tbody>
</table>';
