$.fn.dataTable.ext.errMode = 'none'

function initializeTable(tableID, tableData) {
    var dataset = new Array()
    showData = Object.keys(tableData).map(value => {
        row = tableData[value]
        var startAddress, nodeAddress, value, totalReg

        if (tableID.includes('modbus')) {
            nodeAddress = row.rowid
            startAddress = row.sadd
            totalReg = row.data_format > 2 ? row.len / 2 : row.len
        } else {
            nodeAddress = row.device
            startAddress = row.object_address
            totalReg = row.points
        }
        value = 0

        nodes = Array.from(
            {
                length: totalReg,
            },
            () => [nodeAddress, startAddress++, value]
        )

        dataset = [...dataset, ...nodes] //merges two array
    })
    // console.log(tableID)
    // console.log(dataset)

    setDatatableProperty(tableID, dataset)
    //$('#' + id).DataTable({ data: [] })
}

//initialize modbus and iec104 table
function setDatatableProperty(id, dataset) {
    var tbody = $('#' + id + ' tbody')

    //console.log(dataset);

    dataset.length === 0
        ? $('#' + id).DataTable({
              data: [],
          })
        : $('#' + id).DataTable({
              data: dataset,
              columns: [
                  {
                      title: 'Row Id',
                  },
                  {
                      title: 'Address',
                  },
                  {
                      title: 'Value',
                  },
              ],
          })
}

//ajax call to get data from text file and updates to table at specific interval
function updateTableUsingTxt(tableID, colID, sqlData = null) {
    var table = $('#' + tableID).DataTable()
    //table.destroy();
    // $(table.column(2).nodes()).fadeIn("fast");
    console.log(sqlData)
    console.log(table.column(colID).data().unique())
    table
        .column(colID)
        .data()
        .unique()
        .map((nodeAddress, index) => {
            //fire ajax call for particular node address to get data from .txt file

            ;(fileName = tableID.includes('modbus')
                ? 'id' + nodeAddress
                : sqlData[nodeAddress].object_address),
                console.log(fileName)

            //test

            //test ends
            $.ajax({
                url: 'data_text/' + fileName + '.txt',
                success: function (result) {
                    // alert(result)
                    if (result === 'fail') {
                        return
                    }

                    var resultArrayIndex = 0
                    console.log(`node address:: ${nodeAddress}`)
                    console.log(result)

                    resultArray = result.toLowerCase().includes('error')
                        ? ''
                        : result.split(',')

                    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
                        var data = this.data()
                        // console.log(data[colID])
                        var value = data[colID]
                        if (data[colID] === nodeAddress) {
                            //console.log(rowIdx + "," + value + "," + nodeAddress)

                            table
                                .cell({
                                    row: rowIdx,
                                    column: 2,
                                })
                                .data(
                                    resultArray === ''
                                        ? 'null'
                                        : resultArray[resultArrayIndex++]
                                    // resultArray === ''
                                    //     ? 'null'
                                    //     : parseFloat(
                                    //           resultArray[resultArrayIndex++]
                                    //       ).toFixed(5)
                                ).draw
                        }
                    }).draw
                },
            })
        })
    /* 
   *Old code getting data from text file using php by ajax calling 
  table
        .column(colID)
        .data()
        .unique()
        .map(nodeAddress => {
            //fire ajax call for particular node address to get data from .txt file
            $.ajax({
                method: 'post',
                data: {
                    ajaxTrafficMonitor: 'getDataToMonitor',
                    id: tableID.includes('modbus')
                        ? 'id' + nodeAddress
                        : nodeAddress,
                },
                success: function (result) {
                    // alert(result)
                    if (result === 'fail') {
                        return
                    }

                    var resultArrayIndex = 0
                    console.log(`node address:: ${nodeAddress}`)
                    console.log(result)

                    resultArray = result.toLowerCase().includes('error')
                        ? ''
                        : result.split(',')

                    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
                        var data = this.data()
                        // console.log(data[colID])
                        var value = data[colID]
                        if (data[colID] === nodeAddress) {
                            //console.log(rowIdx + "," + value + "," + nodeAddress)

                            table
                                .cell({
                                    row: rowIdx,
                                    column: 2,
                                })
                                .data(
                                    resultArray === ''
                                        ? 'null'
                                        : resultArray[resultArrayIndex++]
                                ).draw
                        }
                    }).draw
                },
            })
        })
*/
    //$(table.column(2).nodes()).fadeOut('fast')
}

function getTableUsingSharedMem() {
    console.log('Inside getDataFromSharedMemory()')
    $.ajax({
        dataType: 'json',
        type: 'post',
        // url: "editrow.php?rwid=" + rwid,  /* data is received from the page itself see $_POST condition in php */
        data: {
            ajaxTrafficMonitor: 'updateData',
        }, //
        success: function (result) {
            console.log(result)
            updateTable(result['ModbusData'], 'modbusMappingTable')
            updateTable(result['IEC104Data'], 'iec104MapppingTable')
        },
    })
}

function updateTable(tableData, tableId) {
    console.log('Updating ' + tableId)
    const table = $('#' + tableId).DataTable()

    resultArrayIndex = 0
    table.rows().every(function () {
        let data = this.data()

        data[2] = tableData[resultArrayIndex++]

        this.data(data)
    })
}
$(function () {
    // setDatatableProperty("modbusMappingTable", []);
    // setDatatableProperty("iec104MapppingTable", []);

    $.ajax({
        dataType: 'json' /* enable this to get json */,
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxTrafficMonitor: 'getAllDetails',
        },
        success: function (data) {
            if (data === 'fail') {
                alert('Could not delete modbus device.')
            } else {
                console.log(data)
                //reloads table
                initializeTable('modbusMappingTable', data['Modbus_Table'])
                initializeTable('iec104MapppingTable', data['IEC104_Table'])

                // setInterval(() => {
                //     updateTableUsingTxt('modbusMappingTable', 0)
                // }, 5000)
                // setInterval(() => {
                //     updateTableUsingTxt(
                //         'iec104MapppingTable',
                //         0,
                //         data['IEC104_Table']
                //     )
                // }, 5000)
                setInterval(() => {
                    getTableUsingSharedMem()
                }, 3000)
            }
        },
    })
})
