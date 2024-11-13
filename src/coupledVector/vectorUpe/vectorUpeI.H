#ifndef vectorUpeI_H
#define vectorUpeI_H

namespace Foam {

   /* Accesses we have:
       z[0] = vector
       z[1] = scalar

       z.x()
       z.y()
       z.z()
       z.p()
       z.e()
   */
   template<>
   auto& CoupledVector<vector, scalar>::VectorUpe::operator[](const label i) {
        if (i == 0) {
            return v_.get<0>(v_); // vector
        } else if (i == 1) {
            return v_.get<1>(v_); // scalar
        } else if (i = 2) {
            return v_.get<2>(v_); // scalar
        } else {
            static_assert(i < SIZE, "Index out of bounds");
        }
    }

   template<>
    const auto& CoupledVector<vector, scalar>::VectorUpe::operator[](const label i) const {
        if (i == 0) {
            return v_.get<0>(v_);
        } else if (i == 1) {
            return v_.get<1>(v_);
        } else if (i = 2) {
            return v_.get<2>(v_);
        } else {
            static_assert(i < SIZE, "Index out of bounds");
        }
    }

   template<>
    scalar CoupledVector<vector, scalar>::VectorUpe::x() const {
        return v_.get<0>(v_).x();
    }

   template<>
    scalar CoupledVector<vector, scalar>::VectorUpe::y() const {
        return v_.get<0>(v_).y();
    }

   template<>
    scalar CoupledVector<vector, scalar>::VectorUpe::z() const {
        return v_.get<0>(v_).z();
    }

   template<>
    scalar CoupledVector<vector, scalar>::VectorUpe::p() const {
        return v_.get<1>(v_);
    }

    template<>
     scalar CoupledVector<vector, scalar>::VectorUpe::e() const {
         return v_.get<2>(v_);
     }
} // end namespace Foam
#endif
