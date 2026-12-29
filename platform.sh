for layer in meta-platform meta-bootloader meta-dataloader meta-application
do
    echo "========== $layer =========="
    find "$layer" -maxdepth 3 -type f | sort
done
for layer in meta-platform meta-bootloader meta-dataloader meta-application
do
    echo "========== $layer =========="

    if [ -f "$layer/conf/layer.conf" ]; then
        cat "$layer/conf/layer.conf"
    else
        echo "Layer configuration not created"
    fi
done
