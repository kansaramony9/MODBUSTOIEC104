function showStructuredBlock(formId) {
    $(`#${formId} #structuredBlockAddr`).show()
    $(`#${formId} #structuredBlockPonts`).show()
    $(`#${formId} #unstructuredBlock`).hide()
}
function showUnstructuredBlock(formId) {
    $(`#${formId} #structuredBlockAddr`).hide()
    $(`#${formId} #structuredBlockPonts`).hide()
    $(`#${formId} #unstructuredBlock`).show()
}

$(function () {
    /* Show/Hide Structured/Unstructed address & points input field */
    $('#objslaveaddtype,#eslaveadd').on('change', function () {
        const val = $(this).val()
        const formId = $(this).closest('form').attr('id')
        const modalId = $(this).closest('div.modal.fade').attr('id')
        console.log(`obj addr type selected : ${val}`)
        console.log()
        console.log($(`#${modalId} #structuredBlock`))
        console.log($(`#${modalId} #unstructuredBlock`))
        if (val == 1) {
            console.log('Showing Structed & Hiding Unstructed 1')
            showStructuredBlock(formId)
        } else {
            console.log('Showing Unstructed & Hiding Structed 0')
            showUnstructuredBlock(formId)
        }
    })

    $('form #addModbusIEC104AddrBtn').on('click', function (e) {
        e.preventDefault()
        console.log('addipport  element clicked')
        const formId = $(this).closest('form').prop('id')

        appendMappingAddressElement(formId)
    })

    $('form #modbusIEC104AddrMapDiv').on('click', '.deleteBtn', function (e) {
        e.preventDefault()
        console.log('deleteing')
        const id = $(this).prop('id')
        const formId = $(this).closest('form').prop('id')
        const connectionType = +$(
            `#${formId} select[name="objslaveaddtype"]`
        ).val()

        console.log($(`#${formId} select[name="objslaveaddtype"]`))
        console.log(formId)
        console.log($(`#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${id}`))

        $(`#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${id}`).remove()
        const totalIPPortRows = $(
            `#${formId} #modbusIEC104AddrMapDiv > div`
        ).length

        console.log(connectionType)
        console.log(totalIPPortRows)
        if (connectionType === 2) {
            if (totalIPPortRows < 1) {
                appendIPPortElement(formId)
            } else if (totalIPPortRows < 2) {
                $(`#${formId} #addIPPortBtn`).show()
                $(`#${formId} div[id^=addrMapRow_2] input[id="ip2"]`).attr({
                    id: 'ip1',
                    name: 'ip1',
                })
                $(`#${formId} div[id^=addrMapRow_2] input[id="port2"]`).attr({
                    id: 'port1',
                    name: 'port1',
                })
                $(`#${formId} div[id^=addrMapRow_2]`).attr({
                    id: 'addrMapRow_1',
                    'data-id': '1',
                })
            }
        }
    })
})

/**
 * Returns id number  of ip and port element added
 * @param {*} formId
 * @returns
 */
function appendIPPortElement(formId) {
    let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv > div`).length
        ? +$(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).data('id')
        : 0
    // let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).data(
    //     'id'
    // )
    //     ? +$(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).data('id')
    //     : 0

    console.log(totalRows)
    if (totalRows >= MAX_TCP_CONNECTIONS) {
    }

    totalRows++

    const htmlEle = `<div id="addrMapRow_${totalRows}" class="form-group" style="display:flex;align-items: center;" data-id="${totalRows}">
    <div style="padding-right: 10px;">
        <input type="number" id="modbus${totalRows}" name="modbus${totalRows}" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required>
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104${totalRows}" name="iec104${totalRows}" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required>
    </div>
    <div>
        <button id="${totalRows}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    // console.log(htmlEle)
    $(`#${formId} #modbusIEC104AddrMapDiv`).append(htmlEle)

    console.log(totalRows)
    // if (totalRows >= 2) {
    //     $(`#${formId} #addIPPortBtn`).hide()
    // }
    return totalRows
}

function appendMappingAddressElement(formId) {
    $(`#${formId} #modbusIEC104AddrMapDiv`).empty()
}
