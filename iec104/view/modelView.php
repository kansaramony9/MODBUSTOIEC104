
<?php

$th1 = "<tr>
<th>Model Id</th>
<th>Model Name</th>
<th>Action</th>
</tr>";
$tr1 = '<tr>';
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
    $tr1 .= '<td>' . $r4['id'] . '</td>
<td>' . $r4['name'] . '</td>
<td><a  title="Edit" data-toggle="modal" data-target="#modelEditModal" data-keyboard="false" style="cursor: pointer" onclick="getModelInfo(\'' . $r4['id'] . '\')" >
<i class="fa fa-edit"></i></a>
<a title="Delete"  style="cursor: pointer;"  id="deleteModel"  onclick="deleteModel(\'' . $r4['id'] . '\')" >
<i class="fa fa-trash-o" ></i></a></td>';
    $tr1 .= '</tr>';
}
$tblView = '<table id="modelTable" class="table table-bordered table-striped" width="100%">
<thead>' . $th1 . '</thead>
<tbody>' . $tr1 . ' </tbody>
</table>';
