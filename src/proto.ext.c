#include "src/gnmi/gnmi/gnmi.pb-c.c"

// protobuf-c's unpack stores new submessages, strings and byte buffers into
// the arrays of repeated fields after it allocated them, without write
// barriers, so the unpacked messages come from the kind that every collection
// rescans. Acton values can retain immutable fields because the unpacked
// message is left to the GC.
void *gnmi_acton_malloc_cb(void *mem_user_data, size_t size) {
    return acton_malloc_rescanned(size);
}

void gnmi_acton_free_cb(void *mem_user_data, void *ptr) {
    return acton_free(ptr);
}
struct ProtobufCAllocator gnmi_acton_alloc = { gnmi_acton_malloc_cb, gnmi_acton_free_cb, NULL };

static struct B_ValueError gnmi_invalid_message_error =
    STATIC_EXCEPTION(B_ValueError, "Invalid gNMI message");
// protobuf-c takes string fields as C strings, which end at a NUL
static struct B_ValueError gnmi_path_nul_error =
    STATIC_EXCEPTION(B_ValueError, "gNMI path contains a NUL byte");
static struct B_ValueError gnmi_model_data_nul_error =
    STATIC_EXCEPTION(B_ValueError, "gNMI model data contains a NUL byte");


void gnmiQ_protoQ___ext_init__() {
   // NOP
}

// proto_path may be reached through another GC object, so the stores into it
// have barriers. The arrays and entries made here stay in locals while they
// are filled, so the stores into them need none.
int path_acton_to_proto(Gnmi__Path *proto_path, gnmiQ_protoQ_Path acton_path) {

    ACTON_STORE(proto_path, proto_path->origin, (char*)actStrToCString(acton_path->origin, &gnmi_path_nul_error));
    ACTON_STORE(proto_path, proto_path->target, (char*)actStrToCString(acton_path->target, &gnmi_path_nul_error));

    size_t n_elem = acton_path->elems->length; 
    gnmiQ_protoQ_PathElem *acton_elems = (gnmiQ_protoQ_PathElem*)(acton_path->elems->data); 

    proto_path->n_elem = n_elem;
    Gnmi__PathElem **elems = acton_calloc(n_elem, sizeof(Gnmi__PathElem*));
    ACTON_STORE(proto_path, proto_path->elem, elems);
    
    for (size_t i = 0; i < n_elem; ++i) {
        Gnmi__PathElem *elem = acton_malloc(sizeof(Gnmi__PathElem));
        gnmi__path_elem__init(elem);
        elem->name = (char*)actStrToCString(acton_elems[i]->name, &gnmi_path_nul_error);
    
        size_t n_key = acton_elems[i]->keys->length;
        elem->n_key = n_key;
        Gnmi__PathElem__KeyEntry **keys = acton_calloc(n_key, sizeof(Gnmi__PathElem__KeyEntry*));
        elem->key = keys;
        B_tuple *acton_keys = (B_tuple*)acton_elems[i]->keys->data;
    
        for (size_t j = 0; j < n_key; ++j) {
            Gnmi__PathElem__KeyEntry *key = acton_malloc(sizeof(Gnmi__PathElem__KeyEntry));
            gnmi__path_elem__key_entry__init(key);
            key->key = (char*)actStrToCString((B_str)acton_keys[j]->components[0], &gnmi_path_nul_error);
            key->value = (char*)actStrToCString((B_str)acton_keys[j]->components[1], &gnmi_path_nul_error);
            keys[j] = key;
        }
        elems[i] = elem;
    }
    return 0;
}

gnmiQ_protoQ_Path path_proto_to_acton(Gnmi__Path *proto_path) {
    // prefix (and other path fields) are optional in gNMI; absent => NULL here.
    if (proto_path == NULL) {
        return gnmiQ_protoQ_PathG_new(B_listD_new(0), actStrFromCString(""), actStrFromCString(""));
    }
    size_t n_elem = proto_path->n_elem;
    B_list elems = B_listD_new(n_elem);
    B_Sequence elem_wit = (B_Sequence)B_SequenceD_listG_witness;

    for (size_t i = 0; i < n_elem; ++i) {
        size_t n_key = proto_path->elem[i]->n_key;
        B_list keys = B_listD_new(n_key);
        B_Sequence key_wit = (B_Sequence)B_SequenceD_listG_witness;

        for (size_t j = 0; j < n_key; ++j) {
            char *key = proto_path->elem[i]->key[j]->key;
            char *value = proto_path->elem[i]->key[j]->value;
            B_tuple pair = $NEWTUPLE(2, actStrFromCString(key), actStrFromCString(value));
            key_wit->$class->append(key_wit, keys, pair);
        }
        elem_wit->$class->append(elem_wit, elems, gnmiQ_protoQ_PathElemG_new(actStrFromCString(proto_path->elem[i]->name), keys));
    }

    B_str origin = actStrFromCString(proto_path->origin);
    B_str target = actStrFromCString(proto_path->target);

    gnmiQ_protoQ_Path acton_path = gnmiQ_protoQ_PathG_new(elems, origin, target);

    return acton_path;
}

gnmiQ_protoQ_CapabilityResponse gnmiQ_protoQ_unpack_CapabilityResponse(B_bytes data) {
    Gnmi__CapabilityResponse *proto_capability_response = gnmi__capability_response__unpack(&gnmi_acton_alloc, data->nbytes, data->str);
    if (proto_capability_response == NULL)
        RAISE_EXC(&gnmi_invalid_message_error);

    size_t n_supported_models = proto_capability_response->n_supported_models;
    Gnmi__ModelData **proto_supported_models = proto_capability_response->supported_models;
    B_list supported_models = B_listD_new(n_supported_models);
    B_Sequence supported_models_wit = (B_Sequence)B_SequenceD_listG_witness;
    for (size_t i = 0; i < n_supported_models; ++i) {
        B_str name = actStrFromCString(proto_supported_models[i]->name);
        B_str organization = actStrFromCString(proto_supported_models[i]->organization);
        B_str version = actStrFromCString(proto_supported_models[i]->version);
        gnmiQ_protoQ_ModelData model = gnmiQ_protoQ_ModelDataG_new(name, organization, version);
        supported_models_wit->$class->append(supported_models_wit, supported_models, model);
    }

    size_t n_supported_encodings = proto_capability_response->n_supported_encodings;
    B_list supported_encodings = B_listD_new(n_supported_encodings);
    B_Sequence supported_encodings_wit = (B_Sequence)B_SequenceD_listG_witness;
    for (size_t i = 0; i < n_supported_encodings; ++i) {
        B_int encoding = to$int(proto_capability_response->supported_encodings[i]);
        supported_encodings_wit->$class->append(supported_encodings_wit, supported_encodings, encoding);
    }

    B_str gnmi_version = actStrFromCString(proto_capability_response->gnmi_version);

    gnmiQ_protoQ_CapabilityResponse capability_response = gnmiQ_protoQ_CapabilityResponseG_new(supported_models, supported_encodings, gnmi_version);
    return capability_response;
}

B_bytes gnmiQ_protoQ_pack_GetRequest(gnmiQ_protoQ_GetRequest acton_get_request) {
    Gnmi__GetRequest get_request;

    gnmi__get_request__init(&get_request);

    // no extension support for now
    get_request.n_extension = 0;

    get_request.prefix = acton_malloc(sizeof(Gnmi__Path));
    gnmi__path__init(get_request.prefix);
    path_acton_to_proto(get_request.prefix, acton_get_request->prefix);

    size_t n_path = acton_get_request->path->length;
    get_request.n_path = n_path;
    get_request.path = acton_calloc(n_path, sizeof(Gnmi__Path*));
    for(size_t i = 0; i < n_path; ++i) {
        get_request.path[i] = acton_malloc(sizeof(Gnmi__Path));
        gnmi__path__init(get_request.path[i]);
        path_acton_to_proto(get_request.path[i], (gnmiQ_protoQ_Path)acton_get_request->path->data[i]);
    }

    size_t n_use_models = acton_get_request->use_models->length;
    gnmiQ_protoQ_ModelData *acton_use_models = (gnmiQ_protoQ_ModelData*)acton_get_request->use_models->data;
    get_request.n_use_models = n_use_models;
    Gnmi__ModelData **use_models = get_request.use_models = acton_calloc(n_use_models, sizeof(Gnmi__ModelData*));

    for (size_t i = 0; i < n_use_models; ++i) {
        Gnmi__ModelData *model = acton_malloc(sizeof(Gnmi__ModelData));
        gnmi__model_data__init(model);

        model->name = (char*)actStrToCString(acton_use_models[i]->name, &gnmi_model_data_nul_error);
        model->organization = (char*)actStrToCString(acton_use_models[i]->organization, &gnmi_model_data_nul_error);
        model->version = (char*)actStrToCString(acton_use_models[i]->version, &gnmi_model_data_nul_error);
        use_models[i] = model;
    }

    get_request.type = acton_get_request->type;
    get_request.encoding = acton_get_request->encoding;

    size_t buffer_size = gnmi__get_request__get_packed_size(&get_request);

    uint8_t *buffer = acton_malloc(buffer_size);
    gnmi__get_request__pack(&get_request, buffer);

    B_bytes ret = actBytesFromCStringLength((char *)buffer, buffer_size);

    return ret;
}

B_bytes gnmiQ_protoQ_pack_SubscribeRequest(gnmiQ_protoQ_SubscribeRequest acton_subscribe_request) {
    Gnmi__SubscribeRequest subscribe_request;

    gnmi__subscribe_request__init(&subscribe_request);

    // no extension support for now
    subscribe_request.n_extension = 0;

    if (acton_subscribe_request->subscribe) {
        gnmiQ_protoQ_SubscriptionList acton_subscription_list = acton_subscribe_request->subscribe;
        subscribe_request.request_case = GNMI__SUBSCRIBE_REQUEST__REQUEST_SUBSCRIBE;
        subscribe_request.subscribe = acton_malloc(sizeof(Gnmi__SubscriptionList));
        //initialize subscription list
        gnmi__subscription_list__init(subscribe_request.subscribe);

        // set prefix path
        subscribe_request.subscribe->prefix = acton_malloc(sizeof(Gnmi__Path));
        gnmi__path__init(subscribe_request.subscribe->prefix);
        path_acton_to_proto(subscribe_request.subscribe->prefix, acton_subscription_list->prefix);

        //various scalar fields
        subscribe_request.subscribe->qos = acton_malloc(sizeof(Gnmi__QOSMarking));
        gnmi__qosmarking__init(subscribe_request.subscribe->qos);
        subscribe_request.subscribe->qos->marking = acton_subscription_list->qos;
        subscribe_request.subscribe->mode = acton_subscription_list->mode;
        subscribe_request.subscribe->allow_aggregation = acton_subscription_list->allow_aggregation;
        subscribe_request.subscribe->encoding = acton_subscription_list->encoding;
        subscribe_request.subscribe->updates_only = acton_subscription_list->updates_only;

        // subscriptions
        size_t n_subscription = acton_subscription_list->subscriptions->length;
        gnmiQ_protoQ_Subscription *acton_subscriptions = (gnmiQ_protoQ_Subscription*)acton_subscription_list->subscriptions->data;
        subscribe_request.subscribe->n_subscription = n_subscription;
        Gnmi__Subscription **subscriptions = subscribe_request.subscribe->subscription = acton_calloc(n_subscription, sizeof(Gnmi__Subscription*));

        for (size_t i = 0; i < n_subscription; ++i) {
            Gnmi__Subscription *subscription = acton_malloc(sizeof(Gnmi__Subscription));
            gnmi__subscription__init(subscription);

            Gnmi__Path *path = acton_malloc(sizeof(Gnmi__Path));
            gnmi__path__init(path);
            path_acton_to_proto(path, acton_subscriptions[i]->path);
            subscription->path = path;

            subscription->mode = acton_subscriptions[i]->mode;
            subscription->sample_interval = acton_subscriptions[i]->sample_interval;
            subscription->suppress_redundant = acton_subscriptions[i]->suppress_redundant;
            subscription->heartbeat_interval = acton_subscriptions[i]->heartbeat_interval;
            subscriptions[i] = subscription;
        }

        // models
        size_t n_use_models = acton_subscription_list->use_models->length;
        gnmiQ_protoQ_ModelData *acton_use_models = (gnmiQ_protoQ_ModelData*)acton_subscription_list->use_models->data;
        subscribe_request.subscribe->n_use_models = n_use_models;
        Gnmi__ModelData **use_models = subscribe_request.subscribe->use_models = acton_calloc(n_use_models, sizeof(Gnmi__ModelData*));

        for (size_t i = 0; i < n_use_models; ++i) {
            Gnmi__ModelData *model = acton_malloc(sizeof(Gnmi__ModelData));
            gnmi__model_data__init(model);

            model->name = (char*)actStrToCString(acton_use_models[i]->name, &gnmi_model_data_nul_error);
            model->organization = (char*)actStrToCString(acton_use_models[i]->organization, &gnmi_model_data_nul_error);
            model->version = (char*)actStrToCString(acton_use_models[i]->version, &gnmi_model_data_nul_error);
            use_models[i] = model;
        }
    }
    else {
        subscribe_request.request_case = GNMI__SUBSCRIBE_REQUEST__REQUEST_POLL;
        subscribe_request.poll = acton_malloc(sizeof(Gnmi__Poll));
        gnmi__poll__init(subscribe_request.poll);
    }

    size_t buffer_size = gnmi__subscribe_request__get_packed_size(&subscribe_request);

    uint8_t *buffer = acton_malloc(buffer_size);
    gnmi__subscribe_request__pack(&subscribe_request, buffer);

    B_bytes ret = actBytesFromCStringLength((char *)buffer, buffer_size);

    return ret;
}

gnmiQ_protoQ_TypedValue typed_val_proto_to_acton(Gnmi__TypedValue* val) {
    if (val == NULL)
        return (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_NotSetValueG_new();
    gnmiQ_protoQ_TypedValue typed_val;
    ProtobufCBinaryData bytes_val;
    B_bytes acton_bytes_val;
    B_bytes b_bytes_val;
    B_str b_str_val;
    int64_t i64_val;
    uint64_t u64_val;
    bool b_bool_val;
    B_str string_val;
    double float_val;
    uint32_t u32_val;
    gnmiQ_protoQ_Decimal64 decimal_val;
    size_t n_element;
    B_list list_val;
    B_Sequence leaflist_wit;
    B_str type_url;
    gnmiQ_protoQ_Any any_val;
    B_dict json_val;
    B_str ascii_val;
    B_bytes proto_val;

    switch(val->value_case) {
        case GNMI__TYPED_VALUE__VALUE__NOT_SET:
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_NotSetValueG_new();
            break;
        case GNMI__TYPED_VALUE__VALUE_STRING_VAL:
            b_str_val = actStrFromCString(val->string_val);
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_StringValueG_new(b_str_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_INT_VAL:
            i64_val = val->int_val;
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_IntValueG_new(i64_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_UINT_VAL:
            u64_val = val->uint_val;
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_UIntValueG_new(u64_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_BOOL_VAL:
            b_bool_val = val->bool_val;
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_BoolValueG_new(b_bool_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_BYTES_VAL:
            bytes_val = val->bytes_val;
            b_bytes_val = actBytesFromCStringLength((char *)bytes_val.data, bytes_val.len);
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_BytesValueG_new(b_bytes_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_FLOAT_VAL:
            float_val = val->float_val;
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_FloatValueG_new(float_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_DOUBLE_VAL:
            float_val = val->double_val;
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_DoubleValueG_new(float_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_DECIMAL_VAL:
            i64_val = val->decimal_val->digits;
            u32_val = val->decimal_val->precision;
            decimal_val = gnmiQ_protoQ_Decimal64G_new(i64_val, u32_val);
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_DecimalValueG_new(decimal_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_LEAFLIST_VAL:
            n_element = val->leaflist_val->n_element;
            list_val = B_listD_new(n_element);

            leaflist_wit = (B_Sequence)B_SequenceD_listG_witness;
            for (size_t i = 0; i < n_element; ++i) {
                Gnmi__TypedValue *leaf_val = val->leaflist_val->element[i];
                gnmiQ_protoQ_TypedValue leaf_typed_val = typed_val_proto_to_acton(leaf_val);
                leaflist_wit->$class->append(leaflist_wit, list_val, leaf_typed_val);
            }
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_LeafListValueG_new(list_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_ANY_VAL:
            type_url = actStrFromCString(val->any_val->type_url);
            bytes_val = val->any_val->value;
            acton_bytes_val = actBytesFromCStringLength((char *)bytes_val.data, bytes_val.len);
            any_val = gnmiQ_protoQ_AnyG_new(type_url, acton_bytes_val);
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_AnyValueG_new(any_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_JSON_VAL:
            bytes_val = val->json_val;
            string_val = actStrFromCStringLengthCopy((const char *)bytes_val.data, bytes_val.len);
            json_val = stdQ_jsonQ_decode(string_val);
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_JsonValueG_new(json_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_JSON_IETF_VAL:
            bytes_val = val->json_ietf_val;
            string_val = actStrFromCStringLengthCopy((const char *)bytes_val.data, bytes_val.len);
            json_val = stdQ_jsonQ_decode(string_val);
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_JsonIetfValueG_new(json_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_ASCII_VAL:
            ascii_val = actStrFromCString(val->ascii_val);
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_AsciiValueG_new(ascii_val);
            break;
        case GNMI__TYPED_VALUE__VALUE_PROTO_BYTES:
            bytes_val = val->proto_bytes;
            proto_val = actBytesFromCStringLength((char *)bytes_val.data, bytes_val.len);
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_ProtoBytesValueG_new(proto_val);
            break;
        default:
            typed_val = (gnmiQ_protoQ_TypedValue)gnmiQ_protoQ_NotSetValueG_new();
            break;
    }

    return typed_val;
}

gnmiQ_protoQ_GetResponse gnmiQ_protoQ_unpack_GetResponse(B_bytes data) {

    Gnmi__GetResponse *get_response = gnmi__get_response__unpack(&gnmi_acton_alloc, data->nbytes, data->str);
    if (get_response == NULL)
        RAISE_EXC(&gnmi_invalid_message_error);

    size_t n_notification = get_response->n_notification;
    B_list notifications = B_listD_new(n_notification);
    B_Sequence notification_wit = (B_Sequence)B_SequenceD_listG_witness;

    for (size_t i = 0; i < n_notification; ++i) {
        int64_t timestamp = get_response->notification[i]->timestamp;
        gnmiQ_protoQ_Path prefix = path_proto_to_acton(get_response->notification[i]->prefix);
        bool atomic = get_response->notification[i]->atomic;

        size_t n_update = get_response->notification[i]->n_update;
        Gnmi__Update **proto_update = get_response->notification[i]->update;

        B_list updates = B_listD_new(n_update);
        B_Sequence update_wit = (B_Sequence)B_SequenceD_listG_witness;

        for (size_t j = 0; j < n_update; ++j) {
            gnmiQ_protoQ_Path update_path = path_proto_to_acton(proto_update[j]->path);
            gnmiQ_protoQ_TypedValue typed_val = typed_val_proto_to_acton(proto_update[j]->val);
            gnmiQ_protoQ_Update acton_update = gnmiQ_protoQ_UpdateG_new(update_path, typed_val, proto_update[j]->duplicates);
            update_wit->$class->append(update_wit, updates, acton_update);
        }

        size_t n_delete = get_response->notification[i]->n_delete_;
        B_list deletes = B_listD_new(n_delete);
        B_Sequence delete_wit = (B_Sequence)B_SequenceD_listG_witness;
        for (size_t j = 0; j < n_delete; ++j) {
            gnmiQ_protoQ_Path acton_delete = path_proto_to_acton(get_response->notification[i]->delete_[j]);
            delete_wit->$class->append(delete_wit, deletes, acton_delete);
	}

        gnmiQ_protoQ_Notification acton_notification = gnmiQ_protoQ_NotificationG_new(timestamp, prefix, updates, deletes, atomic);
        notification_wit->$class->append(notification_wit, notifications, acton_notification);
    }
    return gnmiQ_protoQ_GetResponseG_new(notifications);
}

gnmiQ_protoQ_SubscribeResponse gnmiQ_protoQ_unpack_SubscribeResponse(B_bytes data) {

    Gnmi__SubscribeResponse *subscribe_response = gnmi__subscribe_response__unpack(&gnmi_acton_alloc, data->nbytes, data->str);
    if (subscribe_response == NULL)
        RAISE_EXC(&gnmi_invalid_message_error);

    gnmiQ_protoQ_Notification acton_notif = NULL;
    bool sync_response = false;

    // skipping extensions for now

    switch (subscribe_response->response_case) {
        case GNMI__SUBSCRIBE_RESPONSE__RESPONSE__NOT_SET:
            break;
        case GNMI__SUBSCRIBE_RESPONSE__RESPONSE_UPDATE: {
            Gnmi__Notification *proto_notif = subscribe_response->update;

            int64_t timestamp = proto_notif->timestamp;
            gnmiQ_protoQ_Path prefix = path_proto_to_acton(proto_notif->prefix);
            bool atomic = proto_notif->atomic;

	    size_t n_update = proto_notif->n_update;
            B_list updates = B_listD_new(n_update);
            B_Sequence update_wit = (B_Sequence)B_SequenceD_listG_witness;
            for (size_t i = 0; i < n_update; ++i) {
                Gnmi__Update *proto_update = proto_notif->update[i];
                gnmiQ_protoQ_Path update_path = path_proto_to_acton(proto_update->path);
                gnmiQ_protoQ_TypedValue typed_val = typed_val_proto_to_acton(proto_update->val);
                gnmiQ_protoQ_Update acton_update = gnmiQ_protoQ_UpdateG_new(update_path, typed_val, proto_update->duplicates);
                update_wit->$class->append(update_wit, updates, acton_update);
	    }

            size_t n_delete = proto_notif->n_delete_;
            B_list deletes = B_listD_new(n_delete);
            B_Sequence delete_wit = (B_Sequence)B_SequenceD_listG_witness;
            for (size_t i = 0; i < n_delete; ++i) {
                gnmiQ_protoQ_Path acton_delete = path_proto_to_acton(proto_notif->delete_[i]);
                delete_wit->$class->append(delete_wit, deletes, acton_delete);
	    }

            acton_notif = gnmiQ_protoQ_NotificationG_new(timestamp, prefix, updates, deletes, atomic);
            break;
        }
        case GNMI__SUBSCRIBE_RESPONSE__RESPONSE_SYNC_RESPONSE:
            sync_response = subscribe_response->sync_response;
            break;
        case GNMI__SUBSCRIBE_RESPONSE__RESPONSE_ERROR:
            // deprecated case
            break;
        default:
            break;
    }
    gnmiQ_protoQ_SubscribeResponse response = gnmiQ_protoQ_SubscribeResponseG_new(subscribe_response->response_case, acton_notif, sync_response);

    return response;
}
