#pragma once

#include <string>
#include <memory>
#include <vector>
#include <macro.hpp>
#include <unordered_map>

class ClassDB;

using FieldAttribute = int;

constexpr FieldAttribute FieldAttributeNone = 0;
constexpr FieldAttribute FieldAttributeSerialized = 1 << 0;

enum class FieldType {
	None = 0,
	Int,
	Float,
	String,
	Bool,
	Vector2,
	Vector3,
	Color,
	Object,
};

using FieldSetter = void(*)(void* instance, const void* value);
using FieldGetter = void(*)(const void* instance, void* value);

template<typename TClass, TField TClass::* field>
FieldSetter make_field_setter(TField TClass::* pointer_to_fieldfield) {
	return [pointer_to_fieldfield](void* instance, const void* value) {
		TClass* obj = static_cast<TClass*>(instance);
		const std::remove_const_t<std::remove_reference_t<decltype(obj->*field)>>* val = static_cast<const std::remove_const_t<std::remove_reference_t<decltype(obj->*field)>>*>(value);
		obj->*field = *val;
	};
}

class FieldInfo {
public:
	std::string name;
	FieldType type = FieldType::None;
	FieldAttribute attributes;
};

class ClassID {
public:
	std::string id;
};

class ClassInfo {
public:
	std::string name;
	ClassID id;

	const ClassInfo* base;

	std::unordered_map<std::string, FieldInfo> fields;
	std::vector<std::string> serialized_fields;

	void register_field(const FieldInfo& field) {
		fields[field.name] = field;
		if (field.attributes & FieldAttributeSerialized) {
			serialized_fields.push_back(field.name);
		}
	}
};

class NullBase {
public:
	static const ClassInfo* get_class_info() {
		return nullptr;
	}

	virtual const ClassInfo* get_instance_class_info() const {
		return nullptr;
	}
};

#define _REGISTER_CLASS_SHARED(TSelf, TBase) \
	public: \
	friend class ClassDB; \
	using Base = ::TBase; \
	using Self = ::TSelf; \
	private: \
	static ClassInfo* get_class_info_mut() { \
		static bool initialized = false; \
		static ClassInfo info; \
		if (!initialized) { \
			initialized = true; \
			info.name = #TSelf; \
			info.id.id = #TSelf; \
			info.base = ::TBase::get_class_info(); \
		} \
		return &info; \
	} \
	public: \
	static const ClassInfo* get_class_info() { \
		return Self::get_class_info_mut(); \
	} \

#define REGISTER_DERIVED_CLASS(TSelf, TBase) \
	_REGISTER_CLASS_SHARED(TSelf, TBase) \
	public: \
	inline const ClassInfo* get_instance_class_info() const override { \
		return Self::get_class_info(); \
	}

#define REGISTER_SUPERCLASS(TSelf) \
	_REGISTER_CLASS_SHARED(TSelf, NullBase) \
	public: \
	inline virtual const ClassInfo* get_instance_class_info() const { \
		return Self::get_class_info(); \
	}

#define _REGISTER_CLASS_IMPL(_1, _2, name, ...) name
#define REGISTER_CLASS(...) \
	EXPAND(_REGISTER_CLASS_IMPL(__VA_ARGS__, REGISTER_DERIVED_CLASS, REGISTER_SUPERCLASS)(__VA_ARGS__))

template<typename T>
concept Reflectable = requires {
	{ T::get_class_info() } -> std::same_as<const ClassInfo*>;
};


template<typename T>
concept HasRegisterFields = requires {
	{ T::register_fields(std::declval<ClassDB&>()) } -> std::same_as<void>;
};

class ClassDB {
private:
	static ClassDB instance;

	std::unordered_map<std::string, const ClassInfo*> classes;

public:
	constexpr static ClassDB& get_instance() {
		return instance;
	}

	template<typename T>
		requires Reflectable<T>
	void register_class() {
		const ClassInfo* info = T::get_class_info();
		if (classes.contains(info->id.id)) {
			return;
		}
		classes[info->id.id] = info;
		if constexpr (HasRegisterFields<T>) {
			T::register_fields(*this);
		}
	}

	void register_all_classes();
};